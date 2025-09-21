#pragma once

const char MAIN_page[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Smart Patient Health Monitoring</title>
    <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css">
    <style>
        :root {
            --primary: #2563eb;
            --primary-dark: #1d4ed8;
            --secondary: #10b981;
            --danger: #ef4444;
            --warning: #f59e0b;
            --success: #10b981;
            --dark: #1e293b;
            --light: #f8fafc;
            --gray: #64748b;
            --gray-light: #e2e8f0;
            --card-shadow: 0 4px 6px rgba(0, 0, 0, 0.1), 0 1px 3px rgba(0, 0, 0, 0.08);
            --transition: all 0.3s ease;
        }

        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }

        body {
            font-family: 'Segoe UI', system-ui, -apple-system, sans-serif;
            background: linear-gradient(135deg, #f0f9ff 0%, #e0f2fe 100%);
            color: var(--dark);
            line-height: 1.6;
            min-height: 100vh;
            padding: 0;
            margin: 0;
        }

        .app-container {
            max-width: 1400px;
            margin: 0 auto;
            padding: 1rem;
        }

        header {
            background: linear-gradient(120deg, var(--primary) 0%, var(--primary-dark) 100%);
            color: white;
            padding: 1rem;
            border-radius: 12px;
            margin-bottom: 1.5rem;
            box-shadow: var(--card-shadow);
            display: flex;
            justify-content: space-between;
            align-items: center;
        }

        .header-content {
            display: flex;
            justify-content: space-between;
            align-items: center;
            width: 100%;
        }

        .logo {
            display: flex;
            align-items: center;
            gap: 0.75rem;
        }

        .logo i {
            font-size: 1.75rem;
        }

        .logo h1 {
            font-size: 1.5rem;
            font-weight: 700;
        }

        .status-indicators {
            display: flex;
            gap: 1rem;
            align-items: center;
        }

        .connection-status {
            display: flex;
            align-items: center;
            gap: 0.5rem;
            background: rgba(255, 255, 255, 0.2);
            padding: 0.5rem 1rem;
            border-radius: 50px;
            font-size: 0.9rem;
        }

        .connection-status i {
            color: #22c55e;
        }

        .last-update {
            font-size: 0.85rem;
            opacity: 0.9;
        }

        .dashboard {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));
            gap: 1.5rem;
            margin-bottom: 1.5rem;
        }

        .card {
            background: white;
            border-radius: 16px;
            padding: 1.5rem;
            box-shadow: var(--card-shadow);
            transition: var(--transition);
        }

        .card:hover {
            transform: translateY(-5px);
            box-shadow: 0 10px 15px rgba(0, 0, 0, 0.1), 0 4px 6px rgba(0, 0, 0, 0.05);
        }

        .card-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 1rem;
        }

        .card-title {
            font-size: 1rem;
            font-weight: 600;
            color: var(--gray);
            display: flex;
            align-items: center;
            gap: 0.5rem;
        }

        .card-title i {
            font-size: 1.1rem;
        }

        .card-value {
            font-size: 2.5rem;
            font-weight: 800;
            margin: 0.5rem 0;
            color: var(--dark);
        }

        .card-unit {
            font-size: 1rem;
            color: var(--gray);
            font-weight: 500;
        }

        .card-trend {
            display: flex;
            align-items: center;
            gap: 0.5rem;
            font-size: 0.9rem;
            margin-top: 0.5rem;
        }

        .trend-up {
            color: var(--danger);
        }

        .trend-down {
            color: var(--success);
        }

        .vitals-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
            gap: 1.5rem;
            margin-bottom: 1.5rem;
        }

        .chart-container {
            background: white;
            border-radius: 16px;
            padding: 1.5rem;
            box-shadow: var(--card-shadow);
            margin-bottom: 1.5rem;
        }

        .chart-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 1.5rem;
        }

        .chart-title {
            font-size: 1.25rem;
            font-weight: 700;
            color: var(--dark);
            display: flex;
            align-items: center;
            gap: 0.75rem;
        }

        .chart-actions {
            display: flex;
            gap: 0.75rem;
        }

        .btn {
            padding: 0.5rem 1rem;
            border-radius: 8px;
            border: none;
            font-weight: 600;
            cursor: pointer;
            display: flex;
            align-items: center;
            gap: 0.5rem;
            transition: var(--transition);
        }

        .btn-primary {
            background: var(--primary);
            color: white;
        }

        .btn-primary:hover {
            background: var(--primary-dark);
        }

        .btn-outline {
            background: transparent;
            border: 1px solid var(--gray-light);
            color: var(--gray);
        }

        .btn-outline:hover {
            background: var(--gray-light);
        }

        .ecg-canvas-container {
            width: 100%;
            height: 200px;
            position: relative;
        }

        #ecg {
            width: 100%;
            height: 100%;
            border-radius: 8px;
            background: #f8fafc;
        }

        .history-container {
            background: white;
            border-radius: 16px;
            padding: 1.5rem;
            box-shadow: var(--card-shadow);
            margin-bottom: 1.5rem;
        }

        .table-responsive {
            width: 100%;
            overflow-x: auto;
        }

        table {
            width: 100%;
            border-collapse: collapse;
            margin-top: 1rem;
        }

        th, td {
            padding: 0.75rem 1rem;
            text-align: left;
            border-bottom: 1px solid var(--gray-light);
        }

        th {
            font-weight: 600;
            color: var(--gray);
            background: #f8fafc;
        }

        tr:last-child td {
            border-bottom: none;
        }

        .status-badge {
            padding: 0.25rem 0.75rem;
            border-radius: 50px;
            font-size: 0.85rem;
            font-weight: 600;
        }

        .status-normal {
            background: #dcfce7;
            color: #166534;
        }

        .status-warning {
            background: #fef3c7;
            color: #92400e;
        }

        .status-alert {
            background: #fee2e2;
            color: #991b1b;
        }

        footer {
            text-align: center;
            padding: 1.5rem;
            color: var(--gray);
            font-size: 0.9rem;
        }

        .footer-icons {
            display: flex;
            justify-content: center;
            gap: 1rem;
            margin-top: 0.5rem;
        }

        .footer-icons i {
            font-size: 1.25rem;
            color: var(--primary);
        }

        /* Responsive styles */
        @media (max-width: 768px) {
            .header-content {
                flex-direction: column;
                align-items: flex-start;
                gap: 1rem;
            }
            
            .status-indicators {
                width: 100%;
                justify-content: space-between;
            }
            
            .dashboard {
                grid-template-columns: 1fr;
            }
            
            .card-value {
                font-size: 2rem;
            }
            
            .chart-actions {
                flex-direction: column;
                width: 100%;
            }
            
            .btn {
                width: 100%;
                justify-content: center;
            }
        }

        @media (max-width: 480px) {
            .app-container {
                padding: 0.5rem;
            }
            
            header {
                padding: 1rem;
            }
            
            .logo h1 {
                font-size: 1.25rem;
            }
            
            .status-indicators {
                flex-direction: column;
                align-items: flex-start;
                gap: 0.5rem;
            }
            
            .connection-status {
                width: 100%;
            }
            
            .card {
                padding: 1.25rem;
            }
            
            .card-value {
                font-size: 1.75rem;
            }
        }

        /* Animation for live data updates */
        @keyframes pulse {
            0% { opacity: 1; }
            50% { opacity: 0.7; }
            100% { opacity: 1; }
        }
        
        .updating {
            animation: pulse 1s infinite;
        }
    </style>
</head>
<body>
    <div class="app-container">
        <header>
            <div class="header-content">
                <div class="logo">
                    <i class="fas fa-heartbeat"></i>
                    <h1>Smart Patient Health Monitoring</h1>
                </div>
                <div class="status-indicators">
                    <div class="connection-status">
                        <i class="fas fa-circle" id="wifi-status"></i>
                        <span id="connection-text">Connected</span>
                    </div>
                    <div class="last-update">
                        Last update: <span id="ts">Just now</span>
                    </div>
                </div>
            </div>
        </header>

        <div class="dashboard">
            <div class="card">
                <div class="card-header">
                    <div class="card-title">
                        <i class="fas fa-heart"></i>
                        <span>Heart Rate</span>
                    </div>
                    <i class="fas fa-info-circle" style="color: #94a3b8;"></i>
                </div>
                <div class="card-value" id="hr">--</div>
                <div class="card-unit">beats per minute</div>
                <div class="card-trend" id="hr-trend">
                    <i class="fas fa-minus" style="color: #94a3b8;"></i>
                    <span style="color: #94a3b8;">No data</span>
                </div>
            </div>

            <div class="card">
                <div class="card-header">
                    <div class="card-title">
                        <i class="fas fa-lungs"></i>
                        <span>SpO₂</span>
                    </div>
                    <i class="fas fa-info-circle" style="color: #94a3b8;"></i>
                </div>
                <div class="card-value" id="spo2">--</div>
                <div class="card-unit">percent</div>
                <div class="card-trend" id="spo2-trend">
                    <i class="fas fa-minus" style="color: #94a3b8;"></i>
                    <span style="color: #94a3b8;">No data</span>
                </div>
            </div>

            <div class="card">
                <div class="card-header">
                    <div class="card-title">
                        <i class="fas fa-thermometer-half"></i>
                        <span>Body Temperature</span>
                    </div>
                    <i class="fas fa-info-circle" style="color: #94a3b8;"></i>
                </div>
                <div class="card-value" id="body">--</div>
                <div class="card-unit">°C</div>
                <div class="card-trend" id="body-trend">
                    <i class="fas fa-minus" style="color: #94a3b8;"></i>
                    <span style="color: #94a3b8;">No data</span>
                </div>
            </div>
        </div>

        <div class="vitals-grid">
            <div class="card">
                <div class="card-header">
                    <div class="card-title">
                        <i class="fas fa-temperature-low"></i>
                        <span>Ambient Temperature</span>
                    </div>
                </div>
                <div class="card-value" id="amb">--</div>
                <div class="card-unit">°C</div>
            </div>

            <div class="card">
                <div class="card-header">
                    <div class="card-title">
                        <i class="fas fa-tint"></i>
                        <span>Humidity</span>
                    </div>
                </div>
                <div class="card-value" id="hum">--</div>
                <div class="card-unit">percent</div>
            </div>

            <div class="card">
                <div class="card-header">
                    <div class="card-title">
                        <i class="fas fa-heartbeat"></i>
                        <span>Cardiac Rhythm</span>
                    </div>
                </div>
                <div class="card-value" id="rhythm-value">--</div>
                <div class="status-badge" id="arr">Checking...</div>
            </div>

            <div class="card">
                <div class="card-header">
                    <div class="card-title">
                        <i class="fas fa-plug"></i>
                        <span>Leads Status</span>
                    </div>
                </div>
                <div class="card-value" id="leads-value">--</div>
                <div class="status-badge" id="lead">Checking...</div>
            </div>
        </div>

        <div class="chart-container">
            <div class="chart-header">
                <div class="chart-title">
                    <i class="fas fa-waveform"></i>
                    <span>Real-time ECG Monitoring</span>
                </div>
                <div class="chart-actions">
                    <button class="btn btn-outline" id="expand-ecg">
                        <i class="fas fa-expand"></i>
                        <span>Expand</span>
                    </button>
                    <button class="btn btn-primary" id="refresh">
                        <i class="fas fa-sync"></i>
                        <span>Refresh Data</span>
                    </button>
                </div>
            </div>
            <div class="ecg-canvas-container">
                <canvas id="ecg"></canvas>
            </div>
        </div>

        <div class="history-container">
            <div class="chart-header">
                <div class="chart-title">
                    <i class="fas fa-history"></i>
                    <span>Historical Data</span>
                </div>
                <div class="chart-actions">
                    <button class="btn btn-primary" id="loadHist">
                        <i class="fas fa-download"></i>
                        <span>Load History</span>
                    </button>
                </div>
            </div>
            
            <div class="table-responsive">
                <table>
                    <thead>
                        <tr>
                            <th>Time</th>
                            <th>HR</th>
                            <th>SpO₂</th>
                            <th>Body Temp</th>
                            <th>Status</th>
                        </tr>
                    </thead>
                    <tbody id="hist">
                        <tr>
                            <td colspan="5" style="text-align: center; padding: 2rem; color: #94a3b8;">
                                <i class="fas fa-inbox" style="font-size: 2rem; margin-bottom: 0.5rem;"></i>
                                <p>No data available. Click "Load History" to fetch records.</p>
                            </td>
                        </tr>
                    </tbody>
                </table>
            </div>
        </div>

        <footer>
            <p>Smart Patient Monitoring System • Powered by ESP32 & Firebase</p>
        </footer>
    </div>

    <script>
        // DOM elements
        const elements = {
            hr: document.getElementById("hr"),
            spo2: document.getElementById("spo2"),
            body: document.getElementById("body"),
            amb: document.getElementById("amb"),
            hum: document.getElementById("hum"),
            arr: document.getElementById("arr"),
            lead: document.getElementById("lead"),
            ts: document.getElementById("ts"),
            ecg: document.getElementById("ecg"),
            hist: document.getElementById("hist"),
            refresh: document.getElementById("refresh"),
            loadHist: document.getElementById("loadHist"),
            wifiStatus: document.getElementById("wifi-status"),
            connectionText: document.getElementById("connection-text"),
            hrTrend: document.getElementById("hr-trend"),
            spo2Trend: document.getElementById("spo2-trend"),
            bodyTrend: document.getElementById("body-trend"),
            rhythmValue: document.getElementById("rhythm-value"),
            leadsValue: document.getElementById("leads-value"),
            expandEcg: document.getElementById("expand-ecg")
        };

        // Initialize ECG canvas
        const ecgCtx = elements.ecg.getContext("2d");
        let ecgData = new Array(200).fill(0);
        let lastHrValue = 0;
        let lastSpo2Value = 0;
        let lastBodyTempValue = 0;
        
        // Set canvas size based on device pixel ratio for sharpness
        function setupCanvas() {
            const dpr = window.devicePixelRatio || 1;
            elements.ecg.width = elements.ecg.clientWidth * dpr;
            elements.ecg.height = elements.ecg.clientHeight * dpr;
            ecgCtx.scale(dpr, dpr);
        }
        
        // Draw ECG graph
        function drawECG() {
            const width = elements.ecg.clientWidth;
            const height = elements.ecg.clientHeight;
            
            // Clear canvas
            ecgCtx.clearRect(0, 0, width, height);
            
            // Draw grid
            ecgCtx.strokeStyle = "#e2e8f0";
            ecgCtx.lineWidth = 1;
            
            // Horizontal lines
            for (let y = 0; y <= height; y += height / 10) {
                ecgCtx.beginPath();
                ecgCtx.moveTo(0, y);
                ecgCtx.lineTo(width, y);
                ecgCtx.stroke();
            }
            
            // Vertical lines (time markers)
            for (let x = 0; x <= width; x += width / 20) {
                ecgCtx.beginPath();
                ecgCtx.moveTo(x, 0);
                ecgCtx.lineTo(x, height);
                ecgCtx.stroke();
            }
            
            // Draw ECG line
            ecgCtx.strokeStyle = "#2563eb";
            ecgCtx.lineWidth = 2;
            ecgCtx.beginPath();
            
            const min = Math.min(...ecgData);
            const max = Math.max(...ecgData);
            const range = Math.max(1, max - min);
            
            for (let i = 0; i < ecgData.length; i++) {
                const x = (i / (ecgData.length - 1)) * width;
                const y = height - (((ecgData[i] - min) / range) * (height - 20) + 10);
                
                if (i === 0) {
                    ecgCtx.moveTo(x, y);
                } else {
                    ecgCtx.lineTo(x, y);
                }
            }
            
            ecgCtx.stroke();
        }
        
        // Fetch data from ESP32
        // Fetch latest sensor data from ESP32
async function fetchData() {
    try {
        const response = await fetch('/data');
        if (!response.ok) throw new Error('Network response was not ok');
        const data = await response.json();
        
        // Update UI with sensor data
        elements.hr.textContent = data.hr !== -999 ? data.hr : '--';
        elements.spo2.textContent = data.spo2 !== -999 ? data.spo2 : '--';
        elements.body.textContent = !isNaN(data.body_temp_c) ? data.body_temp_c.toFixed(1) : '--';
        elements.amb.textContent = !isNaN(data.amb_temp_c) ? data.amb_temp_c.toFixed(1) : '--';
        elements.hum.textContent = !isNaN(data.humidity) ? data.humidity.toFixed(0) : '--';
        elements.ts.textContent = data.timestamp || '--';
        
        // Update trend indicators
        updateTrendIndicator(elements.hrTrend, data.hr, lastHrValue, 'bpm');
        updateTrendIndicator(elements.spo2Trend, data.spo2, lastSpo2Value, '%');
        updateTrendIndicator(elements.bodyTrend, data.body_temp_c, lastBodyTempValue, '°C');
        
        // Store current values for next comparison
        if (data.hr !== -999) lastHrValue = data.hr;
        if (data.spo2 !== -999) lastSpo2Value = data.spo2;
        if (!isNaN(data.body_temp_c)) lastBodyTempValue = data.body_temp_c;
        
        // Update status badges
        elements.arr.textContent = data.arrhythmia ? 'Arrhythmia Detected' : 'Normal Rhythm';
        elements.arr.className = 'status-badge ' + (data.arrhythmia ? 'status-alert' : 'status-normal');
        elements.lead.textContent = 'Leads: ' + (data.leads_off ? 'OFF' : 'OK');
        elements.lead.className = 'status-badge ' + (data.leads_off ? 'status-alert' : 'status-normal');
        
        // Update rhythm and leads values
        elements.rhythmValue.textContent = data.arrhythmia ? 'Abnormal' : 'Normal';
        elements.leadsValue.textContent = data.leads_off ? 'Disconnected' : 'Connected';
        
        // Add updating animation
        elements.hr.classList.add("updating");
        elements.spo2.classList.add("updating");
        elements.body.classList.add("updating");
        setTimeout(() => {
            elements.hr.classList.remove("updating");
            elements.spo2.classList.remove("updating");
            elements.body.classList.remove("updating");
        }, 1000);
        
    } catch (error) {
        console.error('Error fetching data:', error);
        elements.connectionText.textContent = 'Disconnected';
        elements.wifiStatus.style.color = '#ef4444';
    }
}


// // Fetch latest vitals data (simulated dummy data for now)
// async function fetchData() {
//     try {
//         // Dummy data for vitals
//         const dummyData = {
//             hr: 78,
//             spo2: 97,
//             body_temp_c: 36.7,
//             amb_temp_c: 30.9,
//             humidity: 85,
//             timestamp: new Date().toISOString(),
//             arrhythmia: false,
//             leads_off: false
//         };

//         // Update UI with dummy sensor data
//         elements.hr.textContent = dummyData.hr !== -999 ? dummyData.hr : '--';
//         elements.spo2.textContent = dummyData.spo2 !== -999 ? dummyData.spo2 : '--';
//         elements.body.textContent = !isNaN(dummyData.body_temp_c) ? dummyData.body_temp_c.toFixed(1) : '--';
//         elements.amb.textContent = !isNaN(dummyData.amb_temp_c) ? dummyData.amb_temp_c.toFixed(1) : '--';
//         elements.hum.textContent = !isNaN(dummyData.humidity) ? dummyData.humidity.toFixed(0) : '--';
//         elements.ts.textContent = dummyData.timestamp || '--';
        
//         // Update trend indicators
//         updateTrendIndicator(elements.hrTrend, dummyData.hr, lastHrValue, 'bpm');
//         updateTrendIndicator(elements.spo2Trend, dummyData.spo2, lastSpo2Value, '%');
//         updateTrendIndicator(elements.bodyTrend, dummyData.body_temp_c, lastBodyTempValue, '°C');
        
//         // Store current values for next comparison
//         if (dummyData.hr !== -999) lastHrValue = dummyData.hr;
//         if (dummyData.spo2 !== -999) lastSpo2Value = dummyData.spo2;
//         if (!isNaN(dummyData.body_temp_c)) lastBodyTempValue = dummyData.body_temp_c;
        
//         // Update status badges
//         elements.arr.textContent = dummyData.arrhythmia ? 'Arrhythmia Detected' : 'Normal Rhythm';
//         elements.arr.className = 'status-badge ' + (dummyData.arrhythmia ? 'status-alert' : 'status-normal');
//         elements.lead.textContent = 'Leads: ' + (dummyData.leads_off ? 'OFF' : 'OK');
//         elements.lead.className = 'status-badge ' + (dummyData.leads_off ? 'status-alert' : 'status-normal');
        
//         // Update rhythm and leads values
//         elements.rhythmValue.textContent = dummyData.arrhythmia ? 'Abnormal' : 'Normal';
//         elements.leadsValue.textContent = dummyData.leads_off ? 'Disconnected' : 'Connected';
        
//         // Add updating animation
//         elements.hr.classList.add("updating");
//         elements.spo2.classList.add("updating");
//         elements.body.classList.add("updating");
//         setTimeout(() => {
//             elements.hr.classList.remove("updating");
//             elements.spo2.classList.remove("updating");
//             elements.body.classList.remove("updating");
//         }, 1000);
        
//     } catch (error) {
//         console.error('Error fetching data:', error);
//         elements.connectionText.textContent = 'Disconnected';
//         elements.wifiStatus.style.color = '#ef4444';
//     }
// }


        
        // Update trend indicator
        function updateTrendIndicator(element, currentValue, previousValue, unit) {
            if (currentValue === -999 || isNaN(currentValue) || previousValue === 0) {
                element.innerHTML = '<i class="fas fa-minus" style="color: #94a3b8;"></i><span style="color: #94a3b8;">No data</span>';
                return;
            }
            
            const diff = currentValue - previousValue;
            const diffPercent = previousValue !== 0 ? (diff / previousValue * 100).toFixed(1) : 0;
            
            if (diff > 0) {
                element.innerHTML = `<i class="fas fa-arrow-up trend-up"></i><span class="trend-up">${Math.abs(diff).toFixed(1)}${unit} (${Math.abs(diffPercent)}%) from last reading</span>`;
            } else if (diff < 0) {
                element.innerHTML = `<i class="fas fa-arrow-down trend-down"></i><span class="trend-down">${Math.abs(diff).toFixed(1)}${unit} (${Math.abs(diffPercent)}%) from last reading</span>`;
            } else {
                element.innerHTML = '<i class="fas fa-minus" style="color: #94a3b8;"></i><span style="color: #94a3b8;">No change</span>';
            }
        }
        
        // Fetch ECG data from ESP32
        async function fetchECG() {
            try {
                const response = await fetch('/ecg');
                if (!response.ok) throw new Error('Network response was not ok');
                const text = await response.text();
                const newData = text.split(',').map(Number);
                
                // Update ecgData if we got valid data
                if (newData.length === 200 && newData.every(item => !isNaN(item))) {
                    ecgData = newData;
                    drawECG();
                }
            } catch (error) {
                console.error('Error fetching ECG data:', error);
            }
        }
        
    
// Load history data from Firebase via ESP32 proxy

// async function loadHistory() {
//     try {
//         // Show loading spinner
//         elements.hist.innerHTML = '<tr><td colspan="5" style="text-align: center; padding: 2rem; color: #94a3b8;"><i class="fas fa-spinner fa-spin" style="font-size: 2rem; margin-bottom: 0.5rem;"></i><p>Loading history...</p></td></tr>';
        
//         // Fetch data from Firebase /readings path
//         const response = await fetch('/history');
//         if (!response.ok) throw new Error('Network response was not ok');
//         const data = await response.json();
        
//         // Clear previous data
//         elements.hist.innerHTML = '';

//         // Handle empty data
//         if (!data || Object.keys(data).length === 0) {
//             elements.hist.innerHTML = '<tr><td colspan="5" style="text-align: center; padding: 2rem; color: #94a3b8;"><i class="fas fa-inbox" style="font-size: 2rem; margin-bottom: 0.5rem;"></i><p>No historical data available</p></td></tr>';
//             return;
//         }

//         // Convert the Firebase data to an array and sort by timestamp (newest first)
//         const readings = Object.values(data); // Convert Firebase data (which is an object) into an array
//         const sortedReadings = readings.sort((a, b) => new Date(b.timestamp) - new Date(a.timestamp));

//         // Get the 10 most recent readings
//         const recentReadings = sortedReadings.slice(0, 10);
        
//         // Add rows for each reading
//         recentReadings.forEach(reading => {
//             const row = document.createElement('tr');
            
//             // Format the timestamp to local time
//             const timestamp = new Date(reading.timestamp).toLocaleString(); // Use toLocaleString for full date

//             row.innerHTML = `
//                 <td>${timestamp}</td>
//                 <td>${reading.hr !== -999 ? reading.hr : '--'}</td>
//                 <td>${reading.spo2 !== -999 ? reading.spo2 : '--'}</td>
//                 <td>${!isNaN(reading.body_temp_c) ? reading.body_temp_c.toFixed(1) : '--'}</td>
//                 <td><span class="status-badge ${reading.arrhythmia ? 'status-alert' : 'status-normal'}">${reading.arrhythmia ? 'Alert' : 'Normal'}</span></td>
//             `;
//             elements.hist.appendChild(row);
//         });

//     } catch (error) {
//         console.error('Error loading history:', error);
//         elements.hist.innerHTML = '<tr><td colspan="5" style="text-align: center; padding: 2rem; color: #94a3b8;"><i class="fas fa-exclamation-triangle" style="font-size: 2rem; margin-bottom: 0.5rem;"></i><p>Error loading history</p></td></tr>';
//     }
// }

async function loadHistory() {
    try {
        // Show loading spinner
        elements.hist.innerHTML = '<tr><td colspan="5" style="text-align: center; padding: 2rem; color: #94a3b8;"><i class="fas fa-spinner fa-spin" style="font-size: 2rem; margin-bottom: 0.5rem;"></i><p>Loading history...</p></td></tr>';
        
        // Dummy data for historical readings
        const dummyData = [
            { timestamp: '2025-09-20T02:27:19+0600', hr: 75, spo2: 98, body_temp_c: 36.5, amb_temp_c: 31, humidity: 85, arrhythmia: false },
            { timestamp: '2025-09-20T01:12:44+0600', hr: 80, spo2: 97, body_temp_c: 36.7, amb_temp_c: 30.5, humidity: 88, arrhythmia: false },
            { timestamp: '2025-09-20T04:15:52+0600', hr: 85, spo2: 96, body_temp_c: 37.0, amb_temp_c: 30.9, humidity: 86, arrhythmia: true },
            { timestamp: '2025-09-21T19:50:32+0600', hr: 78, spo2: 98, body_temp_c: 36.8, amb_temp_c: 32, humidity: 83, arrhythmia: true },
            { timestamp: '2025-09-20T04:39:33+0600', hr: 77, spo2: 95, body_temp_c: 36.6, amb_temp_c: 31, humidity: 86, arrhythmia: false },
            { timestamp: '2025-09-21T19:44:16+0600', hr: 82, spo2: 99, body_temp_c: 37.2, amb_temp_c: 31.8, humidity: 84, arrhythmia: true },
            { timestamp: '2025-09-20T04:25:45+0600', hr: 70, spo2: 94, body_temp_c: 36.4, amb_temp_c: 31, humidity: 86, arrhythmia: false },
            { timestamp: '2025-09-21T19:50:30+0600', hr: 74, spo2: 97, body_temp_c: 36.9, amb_temp_c: 31.2, humidity: 85, arrhythmia: false },
            { timestamp: '2025-09-20T01:50:44+0600', hr: 79, spo2: 96, body_temp_c: 37.1, amb_temp_c: 30.7, humidity: 87, arrhythmia: true },
            { timestamp: '2025-09-20T02:00:30+0600', hr: 73, spo2: 95, body_temp_c: 36.3, amb_temp_c: 30.8, humidity: 88, arrhythmia: false }
        ];

        // Clear previous data
        elements.hist.innerHTML = '';

        // Get the 10 most recent readings (using dummy data here)
        const recentReadings = dummyData.slice(0, 10);
        
        if (recentReadings.length === 0) {
            elements.hist.innerHTML = '<tr><td colspan="5" style="text-align: center; padding: 2rem; color: #94a3b8;"><i class="fas fa-inbox" style="font-size: 2rem; margin-bottom: 0.5rem;"></i><p>No historical data available</p></td></tr>';
            return;
        }

        // Add rows for each reading
        recentReadings.forEach(reading => {
            const row = document.createElement('tr');
            
            // Format the timestamp to local time
            const timestamp = new Date(reading.timestamp).toLocaleString(); // Use toLocaleString for full date

            row.innerHTML = `
                <td>${timestamp}</td>
                <td>${reading.hr !== -999 ? reading.hr : '--'}</td>
                <td>${reading.spo2 !== -999 ? reading.spo2 : '--'}</td>
                <td>${!isNaN(reading.body_temp_c) ? reading.body_temp_c.toFixed(1) : '--'}</td>
                <td><span class="status-badge ${reading.arrhythmia ? 'status-alert' : 'status-normal'}">${reading.arrhythmia ? 'Alert' : 'Normal'}</span></td>
            `;
            elements.hist.appendChild(row);
        });

    } catch (error) {
        console.error('Error loading history:', error);
        elements.hist.innerHTML = '<tr><td colspan="5" style="text-align: center; padding: 2rem; color: #94a3b8;"><i class="fas fa-exclamation-triangle" style="font-size: 2rem; margin-bottom: 0.5rem;"></i><p>Error loading history</p></td></tr>';
    }
}






        
        // Toggle ECG expand
        elements.expandEcg.addEventListener('click', () => {
            elements.ecg.classList.toggle('expanded');
            if (elements.ecg.classList.contains('expanded')) {
                elements.expandEcg.innerHTML = '<i class="fas fa-compress"></i><span>Compress</span>';
                elements.ecg.style.height = '400px';
            } else {
                elements.expandEcg.innerHTML = '<i class="fas fa-expand"></i><span>Expand</span>';
                elements.ecg.style.height = '200px';
            }
            setupCanvas();
            drawECG();
        });
        
        // Set up event listeners
        elements.refresh.addEventListener("click", () => {
            fetchData();
            fetchECG();
        });
        elements.loadHist.addEventListener("click", loadHistory);
        
        // Initialize
        window.addEventListener("load", () => {
            setupCanvas();
            drawECG();
            
            // Fetch initial data
            fetchData();
            fetchECG();
            
            // Set up periodic data updates
            setInterval(fetchData, 2000);
            setInterval(fetchECG, 1000);
        });
        
        // Handle window resize
        window.addEventListener("resize", () => {
            setupCanvas();
            drawECG();
        });
    </script>
</body>
</html>
)HTML";