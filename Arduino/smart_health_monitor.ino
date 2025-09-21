#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>

// ---------- Display ----------
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- MAX30105 ----------
#include "MAX30105.h"
#include "heartRate.h"
#include "spo2_algorithm.h"

// ---------- DHT11 ----------
#include <DHT.h>

// ---------- DS18B20 ----------
#include <OneWire.h>
#include <DallasTemperature.h>

// ---------- HTTP / Firebase ----------
#include <HTTPClient.h>
#include <Firebase_ESP_Client.h>

// ---------- Time ----------
#include <time.h>

// ---------- Local UI page ----------
#include "PageIndex.h"

// ===================== WiFi =====================
const char* ssid     = "ESP_TEST";
const char* password = "12345678";

// ===================== Firebase =====================
#define FIREBASE_HOST "https://patientmonitor-a4976-default-rtdb.firebaseio.com/"
#define FIREBASE_TOKEN "6pNqqX5BAinM1wr2kIZXlzWl3XCAbbXosLEVHLpX"
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig configFB;

// ===================== ThingSpeak =====================
const String thingspeak_api_key = "CY57AWJQ9MY3X4A3";
const String thingspeak_url     = "http://api.thingspeak.com/update";

// ===================== OLED =====================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ===================== Pins =====================
// I2C MAX30102: SDA=21, SCL=22 (set via Wire.begin)
#define SDA_PIN 21
#define SCL_PIN 22

// AD8232
#define ECG_OUT_PIN 36   // VP (ADC1_CH0)
#define LO_MINUS_PIN 27
#define LO_PLUS_PIN  14

// DS18B20
#define DS18B20_PIN 15

// DHT11
#define DHTPIN  4
#define DHTTYPE DHT11

// ===================== Sensor Objects =====================
MAX30105 particleSensor;
DHT dht(DHTPIN, DHTTYPE);
OneWire oneWire(DS18B20_PIN);
DallasTemperature ds18b20(&oneWire);

// ===================== Web Server =====================
WebServer server(80);

// ===================== Runtime State =====================
// ECG sampling ~250 Hz
const uint16_t ECG_FS = 250;
const uint32_t ECG_INTERVAL_MS = 1000UL / 250UL; // 4 ms
volatile uint32_t lastEcgMs = 0;

const int ECG_BUF_LEN = 512;       // circular buffer for last ~2s
float ecgBuf[ECG_BUF_LEN];
volatile int ecgHead = 0;

// Downsampled ECG for web sparkline (about ~200 pts)
const int ECG_WEB_LEN = 200;
float ecgWeb[ECG_WEB_LEN];
int ecgWebHead = 0;

// HR/SpO2
uint32_t lastBeat = 0;

// MAX30102 averaging
#define RATE_SIZE 4
byte rates[RATE_SIZE];
byte rateSpot = 0;
float beatsPerMinute;
int beatAvg;

// Buffers for IR and Red values for SPO2 algorithm
#define BUFFER_SIZE 100
uint32_t irBuffer[BUFFER_SIZE];
uint32_t redBuffer[BUFFER_SIZE];

// For SPO2 calculation
int32_t spo2 = -999;
int8_t validSPO2;
int32_t heartRate = -999; 
int8_t validHeartRate;

// For heart rate smoothing
const int HR_SMOOTHING = 10;
int32_t hrHistory[HR_SMOOTHING];
int hrIndex = 0;
int32_t smoothedHR = 0;

// Threshold for finger detection
const long fingerThreshold = 50000;

// Vitals
float ambTemp = NAN, ambHum = NAN;
float bodyTemp = NAN;
bool leadsOff = false;
bool arrhythmia = false;

// Upload cadence
uint32_t lastVitalsUpload = 0;
const uint32_t VITALS_UPLOAD_MS = 10000; // 10s

uint32_t lastThingSpeak = 0;
const uint32_t TS_UPLOAD_MS = 15000; // 15s

// Screen
uint32_t lastOled = 0;
const uint32_t OLED_MS = 500; // 2 fps

// AI invocation cadence
uint32_t lastAI = 0;
const uint32_t AI_MS = 2000; // every 2s on a sliding window

// MAX30102 sampling
uint32_t lastMax30102Sample = 0;
const uint32_t MAX30102_SAMPLE_INTERVAL = 10; // 10ms for 100Hz sampling

// Time / NTP
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 6 * 3600; // Asia/Dhaka (UTC+6)
const int   daylightOffset_sec = 0;

// Forward declares
void setupWiFi();
void setupFirebase();
void setupMAX30102();
void setupOLED();
void setupWeb();
void sampleECG();
void readDHT();
void readDS18B20();
void sampleMAX30102();
void processMAX30102();
void updateOLED();
void uploadFirebase();
void uploadThingSpeak();
String timestampISO8601();
void handleRoot();
void handleData();
void handleECG();
void handleHistoryProxy();

// Simple arrhythmia detection based on variance
bool ai_detect_arrhythmia(const float* ecg_signal, int length, float fs) {
  if (length < 100) return false;

  // Calculate mean of ECG signal
  float mean = 0;
  for (int i = 0; i < length; i++) {
    mean += ecg_signal[i];
  }
  mean /= length;

  // Calculate variance of ECG signal
  float variance = 0;
  for (int i = 0; i < length; i++) {
    variance += (ecg_signal[i] - mean) * (ecg_signal[i] - mean);
  }
  variance /= length;

  // If variance is above a threshold, consider it arrhythmia
  return variance > 500.0f;  // Threshold value, tune as needed
}

// ===================== SETUP =====================
void setup() {
  Serial.begin(115200);
  delay(100);

  // I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Sensors
  dht.begin();
  ds18b20.begin();
  pinMode(LO_MINUS_PIN, INPUT);
  pinMode(LO_PLUS_PIN, INPUT);

  setupWiFi();
  setupFirebase();
  setupMAX30102();
  setupOLED();
  setupWeb();

  // Time
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  // Prime buffers
  for (int i=0;i<ECG_BUF_LEN;i++) ecgBuf[i] = 0;
  for (int i=0;i<ECG_WEB_LEN;i++) ecgWeb[i] = 0;
  for (int i=0;i<BUFFER_SIZE;i++) {
    irBuffer[i] = 0;
    redBuffer[i] = 0;
  }
  for (int i=0;i<HR_SMOOTHING;i++) hrHistory[i] = 0;

  Serial.println("Setup complete.");
}

// ===================== LOOP =====================
void loop() {
  // Handle web
  server.handleClient();

  // ECG sampling @ ~250 Hz
  uint32_t now = millis();
  if (now - lastEcgMs >= ECG_INTERVAL_MS) {
    lastEcgMs = now;
    sampleECG();
  }

  // MAX30102 sampling @ 100 Hz
  if (now - lastMax30102Sample >= MAX30102_SAMPLE_INTERVAL) {
    lastMax30102Sample = now;
    sampleMAX30102();
  }

  // Slow sensors
  static uint32_t lastSlow = 0;
  if (now - lastSlow >= 1000) { // once per second
    lastSlow = now;
    readDHT();
    readDS18B20();
    processMAX30102(); // Process MAX30102 data
  }

  // OLED
  if (now - lastOled >= OLED_MS) {
    lastOled = now;
    updateOLED();
  }

  // AI arrhythmia
  if (now - lastAI >= AI_MS) {
    lastAI = now;
    // Copy a 2s window (500 samples) from circular buffer
    const int WIN = min(500, ECG_BUF_LEN);
    float window[WIN];
    int idx = (ecgHead - WIN + ECG_BUF_LEN) % ECG_BUF_LEN;
    for (int i=0;i<WIN;i++) {
      window[i] = ecgBuf[(idx + i) % ECG_BUF_LEN];
    }
    arrhythmia = ai_detect_arrhythmia(window, WIN, (float)ECG_FS);
  }

  // Firebase upload
  if (now - lastVitalsUpload >= VITALS_UPLOAD_MS) {
    lastVitalsUpload = now;
    uploadFirebase();
  }

  // ThingSpeak upload
  if (now - lastThingSpeak >= TS_UPLOAD_MS) {
    lastThingSpeak = now;
    uploadThingSpeak();
  }
}

// ===================== IMPLEMENTATION =====================

void setupWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.printf("Connecting to WiFi: %s", ssid);
  int dots = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
    if (++dots % 20 == 0) Serial.println();
  }
  Serial.println("\nWiFi connected. IP: " + WiFi.localIP().toString());
}

void setupFirebase() {
  configFB.database_url = FIREBASE_HOST;
  configFB.signer.tokens.legacy_token = FIREBASE_TOKEN;

  Firebase.begin(&configFB, &auth);
  
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected, retrying...");
    return;
  }
  
  Serial.println("Firebase initialized successfully.");
}

void setupMAX30102() {
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("MAX30102 not found. Check wiring/power.");
    return;
  }

  Serial.println("MAX30102 initialized.");

  // Configure sensor with optimal settings
  byte ledBrightness = 0x1F; // Medium brightness
  byte sampleAverage = 8;    // More averaging for stability
  byte ledMode = 2;          // Red + IR
  int sampleRate = 100;      // 100Hz sample rate
  int pulseWidth = 215;      // Medium pulse width
  int adcRange = 4096;       // Standard range

  particleSensor.setup(ledBrightness, sampleAverage, ledMode, sampleRate, pulseWidth, adcRange);
  particleSensor.setPulseAmplitudeRed(0x1F);
  particleSensor.setPulseAmplitudeGreen(0);
  
  // Initialize heart rate variables
  for (byte x = 0; x < RATE_SIZE; x++)
    rates[x] = 0;
}

void setupOLED() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    return;
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Smart Patient Monitor");
  display.println("WiFi: " + WiFi.localIP().toString());
  display.display();
}

void setupWeb() {
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/ecg", handleECG);
  server.on("/history", handleHistoryProxy);
  server.begin();
  Serial.println("HTTP server started.");
}

void sampleECG() {
  // Read ECG signal
  int raw = analogRead(ECG_OUT_PIN);

  // Remove DC offset (center around 0)
  static int baseline = 2048;  // ADC midpoint
  int centered = raw - baseline;

  // Apply bandpass filter (0.5-40 Hz)
  static float prevFiltered = 0;
  static float prevPrevFiltered = 0;
  static float prevRaw = 0;
  static float prevPrevRaw = 0;
  
  // Butterworth bandpass filter coefficients (0.5-40Hz, 250Hz sampling)
  float filtered = 0.9565 * prevFiltered - 0.9157 * prevPrevFiltered +
                    0.9565 * centered - 1.9131 * prevRaw + 0.9565 * prevPrevRaw;

  // Update previous values
  prevPrevFiltered = prevFiltered;
  prevFiltered = filtered;
  prevPrevRaw = prevRaw;
  prevRaw = centered;

  // Amplify the signal
  filtered *= 10.0;

  ecgBuf[ecgHead] = filtered;
  
  // Downsample for web display (every 2.5 samples)
  static int sampleCount = 0;
  if (sampleCount++ >= 2) {
    sampleCount = 0;
    ecgWeb[ecgWebHead] = filtered;
    ecgWebHead = (ecgWebHead + 1) % ECG_WEB_LEN;
  }
  ecgHead = (ecgHead + 1) % ECG_BUF_LEN;
}

void sampleMAX30102() {
  // Get new data from MAX30102
  while (particleSensor.available() == false)
    particleSensor.check();

  // Shift the buffer to make room for new data
  for (byte i = 0; i < BUFFER_SIZE - 1; i++) {
    redBuffer[i] = redBuffer[i + 1];
    irBuffer[i] = irBuffer[i + 1];
  }

  // Add new data to the end of the buffer
  redBuffer[BUFFER_SIZE - 1] = particleSensor.getRed();
  irBuffer[BUFFER_SIZE - 1] = particleSensor.getIR();
  particleSensor.nextSample();
}

void processMAX30102() {
  // Calculate heart rate and SpO2 using the algorithm
  maxim_heart_rate_and_oxygen_saturation(irBuffer, BUFFER_SIZE, redBuffer, &spo2, &validSPO2, &heartRate, &validHeartRate);

  // Get IR value for signal quality check
  long irValue = particleSensor.getIR();

  // Smooth the heart rate values with more aggressive filtering
  if (validHeartRate && heartRate > 50 && heartRate < 120) { // Only accept reasonable values
    hrHistory[hrIndex] = heartRate;
    hrIndex = (hrIndex + 1) % HR_SMOOTHING;
    
    // Calculate median instead of average for more robustness
    int32_t tempArray[HR_SMOOTHING];
    for (int i = 0; i < HR_SMOOTHING; i++) {
      tempArray[i] = hrHistory[i];
    }
    
    // Simple bubble sort for median calculation
    for (int i = 0; i < HR_SMOOTHING-1; i++) {
      for (int j = 0; j < HR_SMOOTHING-i-1; j++) {
        if (tempArray[j] > tempArray[j+1]) {
          int32_t temp = tempArray[j];
          tempArray[j] = tempArray[j+1];
          tempArray[j+1] = temp;
        }
      }
    }
    
    smoothedHR = tempArray[HR_SMOOTHING/2]; // Median value
  }

  // Check if finger is detected
  if (irValue < fingerThreshold) {
    Serial.println("No finger detected");
    smoothedHR = -999;
    spo2 = -999;
    
    // Reset values when no finger is detected
    for (int i = 0; i < HR_SMOOTHING; i++) {
      hrHistory[i] = 0;
    }
  }

  Serial.printf("IR: %ld, HR: %d, SpO2: %d\n", irValue, (int)smoothedHR, (int)spo2);
}

void readDHT() {
  ambHum = dht.readHumidity();
  ambTemp = dht.readTemperature(); // Celsius
}

void readDS18B20() {
  ds18b20.requestTemperatures();
  bodyTemp = ds18b20.getTempCByIndex(0);
}

void updateOLED() {
  display.clearDisplay();
  display.setCursor(0,0);
  display.setTextSize(1);
  display.println("Smart Patient Monitor");
  display.setTextSize(1);
  display.printf("HR: %3d bpm  SpO2: %2d%%\n", (int)smoothedHR, (int)spo2);
  display.printf("Body: %.1f C  Amb: %.1f C\n", bodyTemp, ambTemp);
  display.printf("Hum : %.0f %%  Leads:%s\n", ambHum, leadsOff ? "OFF" : "OK");
  display.printf("Arrhythmia: %s\n", arrhythmia ? "YES" : "NO");

  // Tiny ECG bar (sparkline)
  int h = 20;
  int y0 = SCREEN_HEIGHT - h - 1;
  display.drawRect(0, y0, SCREEN_WIDTH, h, SSD1306_WHITE);
  // plot last 128 points from ecgWeb (scaled)
  float minV=  1e9, maxV = -1e9;
  for (int i=0;i<SCREEN_WIDTH;i++) {
    float v = ecgWeb[( (ecgWebHead - 1 - i + ECG_WEB_LEN) % ECG_WEB_LEN )];
    if (v < minV) minV = v;
    if (v > maxV) maxV = v;
  }
  float span = (maxV - minV);
  if (span < 1) span = 1;
  int prevY = y0 + h/2;
  for (int x=0;x<SCREEN_WIDTH;x++) {
    float v = ecgWeb[( (ecgWebHead - 1 - x + ECG_WEB_LEN) % ECG_WEB_LEN )];
    int y = y0 + h - 1 - (int)(( (v - minV) / span) * (h-2));
    display.drawPixel(SCREEN_WIDTH-1-x, y, SSD1306_WHITE);
    if (x>0) display.drawLine(SCREEN_WIDTH-x, prevY, SCREEN_WIDTH-1-x, y, SSD1306_WHITE);
    prevY = y;
  }

  display.display();
}

String timestampISO8601() {
  time_t now;
  time(&now);
  struct tm timeinfo;
  localtime_r(&now, &timeinfo);
  char buf[32];
  strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S%z", &timeinfo);
  return String(buf);
}

void uploadFirebase() {
  if (WiFi.status() != WL_CONNECTED) return;
  
  // Create a simpler timestamp key
  String ts = String(millis());
  
  FirebaseJson json;
  json.set("timestamp", timestampISO8601());
  json.set("hr", (int)smoothedHR);
  json.set("spo2", (int)spo2);
  json.set("body_temp_c", bodyTemp);
  json.set("amb_temp_c", ambTemp);
  json.set("humidity", ambHum);
  json.set("leads_off", leadsOff);
  json.set("arrhythmia", arrhythmia);

  String path = "/readings/" + ts;
  bool ok = Firebase.RTDB.setJSON(&fbdo, path.c_str(), &json);
  if (!ok) {
    Serial.printf("Firebase setJSON failed: %s\n", fbdo.errorReason().c_str());
  } else {
    Serial.println("Firebase upload ok: " + ts);
  }
}

void uploadThingSpeak() {
  if (WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  String url = thingspeak_url + "?api_key=" + thingspeak_api_key +
               "&field1=" + String(smoothedHR) +
               "&field2=" + String(spo2) +
               "&field3=" + String(bodyTemp,1) +
               "&field4=" + String(ambTemp,1) +
               "&field5=" + String(ambHum,0) +
               "&field6=" + String(arrhythmia ? 1 : 0);
  http.begin(url);
  int code = http.GET();
  if (code > 0) {
    String resp = http.getString();
    Serial.printf("ThingSpeak code=%d resp=%s\n", code, resp.c_str());
  } else {
    Serial.printf("ThingSpeak failed: %s\n", http.errorToString(code).c_str());
  }
  http.end();
}

// ===================== HTTP Handlers =====================

void handleRoot() {
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", MAIN_page);
}

void handleData() {
  // Latest vitals as JSON
  String ts = timestampISO8601();
  String json = "{";
  json += "\"timestamp\":\""+ts+"\","; 
  json += "\"hr\":" + String(smoothedHR) + ","; 
  json += "\"spo2\":" + String(spo2) + ",";
  json += "\"body_temp_c\":" + String(bodyTemp,1) + ",";
  json += "\"amb_temp_c\":" + String(ambTemp,1) + ",";
  json += "\"humidity\":" + String(ambHum,0) + ",";
  json += "\"leads_off\":" + String(leadsOff ? "true":"false") + ",";
  json += "\"arrhythmia\":" + String(arrhythmia ? "true":"false");
  json += "}";
  server.send(200, "application/json", json);
}


void handleECG() {
  // Return latest ECG_WEB_LEN points as CSV for light JS plotting
  String out;
  out.reserve(ECG_WEB_LEN * 6);
  for (int i=0;i<ECG_WEB_LEN;i++) {
    int idx = (ecgWebHead + i) % ECG_WEB_LEN;
    out += String(ecgWeb[idx], 2);
    if (i < ECG_WEB_LEN-1) out += ",";
  }
  server.send(200, "text/plain", out);
}

void handleHistoryProxy() {
  if (WiFi.status() != WL_CONNECTED) {
    server.send(503, "application/json", "{\"error\":\"offline\"}");
    return;
  }

  HTTPClient http;
  String url = String(FIREBASE_HOST) + "/readings.json";  // Firebase path for historical data
  Serial.println("Fetching history from: " + url);
  
  http.begin(url);
  int code = http.GET();
  
  Serial.println("HTTP Response Code: " + String(code));
  if (code > 0) {
    String payload = http.getString();
    Serial.println("Received Payload: " + payload);
    server.send(200, "application/json", payload);  // Send data to the frontend
  } else {
    Serial.println("Failed to fetch data: " + http.errorToString(code));
    server.send(502, "application/json", "{\"error\":\"fetch_failed\"}");  // Return error message
  }
  http.end();
}


