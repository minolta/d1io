#ifndef HTML_H
#define HTML_H
#include <Arduino.h>

const char configfile_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
  <head>
    <meta charset="UTF-8" />
    <title>D1IO Controller & Telemetry</title>
    <meta name="viewport" content="width=device-width, initial-scale=1" />
    <style>
      @import url('https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700;800&family=JetBrains+Mono:wght@400;500&display=swap');

      * {
        box-sizing: border-box;
        margin: 0;
        padding: 0;
      }

      body {
        font-family: 'Inter', system-ui, -apple-system, sans-serif;
        background-color: #060913;
        background-image: 
          radial-gradient(at 10%% 10%%, rgba(99, 102, 241, 0.12) 0px, transparent 50%%),
          radial-gradient(at 90%% 20%%, rgba(168, 85, 247, 0.1) 0px, transparent 50%%),
          radial-gradient(at 50%% 80%%, rgba(16, 185, 129, 0.08) 0px, transparent 50%%);
        background-attachment: fixed;
        color: #f8fafc;
        min-height: 100vh;
        line-height: 1.5;
        padding: 2rem 1rem;
      }

      .dashboard-container {
        max-width: 1400px;
        margin: 0 auto;
      }

      /* Header Styling */
      .dashboard-header {
        background: rgba(15, 23, 42, 0.65);
        border: 1px solid rgba(255, 255, 255, 0.08);
        border-radius: 20px;
        padding: 1.75rem 2rem;
        margin-bottom: 2rem;
        backdrop-filter: blur(16px);
        -webkit-backdrop-filter: blur(16px);
        box-shadow: 0 10px 30px -10px rgba(0, 0, 0, 0.5), inset 0 1px 0 rgba(255, 255, 255, 0.1);
      }

      .header-main {
        display: flex;
        align-items: center;
        justify-content: space-between;
        gap: 1rem;
        margin-bottom: 1.25rem;
        flex-wrap: wrap;
      }

      .header-title-group {
        display: flex;
        align-items: center;
        gap: 1rem;
      }

      .header-title-group h1 {
        font-size: 1.9rem;
        font-weight: 800;
        letter-spacing: -0.02em;
        background: linear-gradient(135deg, #818cf8 0%%, #c084fc 50%%, #34d399 100%%);
        -webkit-background-clip: text;
        -webkit-text-fill-color: transparent;
      }

      .status-badge {
        background: rgba(16, 185, 129, 0.12);
        color: #34d399;
        padding: 0.35rem 0.85rem;
        border-radius: 9999px;
        font-size: 0.8rem;
        font-weight: 600;
        letter-spacing: 0.03em;
        border: 1px solid rgba(52, 211, 153, 0.3);
        display: inline-flex;
        align-items: center;
        box-shadow: 0 0 12px rgba(16, 185, 129, 0.2);
      }

      .status-badge::before {
        content: '';
        display: inline-block;
        width: 8px;
        height: 8px;
        background-color: #34d399;
        border-radius: 50%%;
        margin-right: 8px;
        box-shadow: 0 0 10px #34d399;
      }

      .pulse {
        animation: pulse-animation 2s infinite ease-in-out;
      }

      @keyframes pulse-animation {
        0%% { opacity: 0.7; transform: scale(0.98); }
        50%% { opacity: 1; transform: scale(1); }
        100%% { opacity: 0.7; transform: scale(0.98); }
      }

      .nav-links {
        display: flex;
        gap: 0.75rem;
      }

      .header-meta {
        display: grid;
        grid-template-columns: repeat(auto-fit, minmax(180px, 1fr));
        gap: 1.25rem;
        border-top: 1px solid rgba(255, 255, 255, 0.08);
        padding-top: 1.25rem;
      }

      .meta-item {
        display: flex;
        flex-direction: column;
        gap: 0.2rem;
      }

      .meta-label {
        font-size: 0.725rem;
        color: #94a3b8;
        text-transform: uppercase;
        letter-spacing: 0.08em;
        font-weight: 600;
      }

      .meta-val {
        font-size: 1.15rem;
        font-weight: 700;
        color: #f1f5f9;
        font-family: 'JetBrains Mono', monospace;
      }

      /* Content Layout */
      .dashboard-content {
        display: grid;
        grid-template-columns: minmax(320px, 420px) 1fr;
        gap: 2rem;
      }

      @media (max-width: 1100px) {
        .dashboard-content {
          grid-template-columns: 1fr;
        }
      }

      .telemetry-section, .control-section {
        display: flex;
        flex-direction: column;
        gap: 2rem;
      }

      h2 {
        font-size: 1.35rem;
        font-weight: 700;
        color: #f1f5f9;
        margin-bottom: 0.5rem;
        display: flex;
        align-items: center;
        gap: 0.6rem;
      }

      h2::before {
        content: '';
        display: inline-block;
        width: 4px;
        height: 1.2rem;
        background: linear-gradient(180deg, #6366f1 0%%, #a855f7 100%%);
        border-radius: 4px;
      }

      /* Readings Grid */
      .readings-grid {
        display: grid;
        grid-template-columns: repeat(auto-fill, minmax(180px, 1fr));
        gap: 1.25rem;
      }

      .reading-card {
        background: rgba(15, 23, 42, 0.55);
        border: 1px solid rgba(255, 255, 255, 0.07);
        border-radius: 16px;
        padding: 1.25rem;
        position: relative;
        overflow: hidden;
        transition: all 0.25s cubic-bezier(0.4, 0, 0.2, 1);
        backdrop-filter: blur(12px);
        -webkit-backdrop-filter: blur(12px);
        box-shadow: 0 4px 15px rgba(0, 0, 0, 0.2);
      }

      .reading-card:hover {
        transform: translateY(-4px);
        background: rgba(30, 41, 59, 0.65);
        border-color: rgba(255, 255, 255, 0.15);
        box-shadow: 0 12px 28px rgba(0, 0, 0, 0.35);
      }

      .reading-card::after {
        content: '';
        position: absolute;
        top: 0;
        left: 0;
        width: 100%%;
        height: 3px;
      }

      .reading-card.accent-blue::after { background: linear-gradient(90deg, #3b82f6, #60a5fa); }
      .reading-card.accent-green::after { background: linear-gradient(90deg, #10b981, #34d399); }
      .reading-card.accent-indigo::after { background: linear-gradient(90deg, #6366f1, #818cf8); }
      .reading-card.accent-orange::after { background: linear-gradient(90deg, #f59e0b, #fbbf24); }
      .reading-card.accent-purple::after { background: linear-gradient(90deg, #a855f7, #c084fc); }

      .card-icon {
        position: absolute;
        right: 1.1rem;
        top: 1.1rem;
        font-size: 1.4rem;
        opacity: 0.3;
        transition: opacity 0.25s ease, transform 0.25s ease;
      }

      .reading-card:hover .card-icon {
        opacity: 0.7;
        transform: scale(1.1);
      }

      .card-label {
        font-size: 0.775rem;
        color: #94a3b8;
        font-weight: 600;
        margin-bottom: 0.4rem;
        text-transform: uppercase;
        letter-spacing: 0.04em;
      }

      .card-value {
        font-size: 1.6rem;
        font-weight: 700;
        color: #f8fafc;
        display: flex;
        align-items: baseline;
        gap: 0.25rem;
        font-family: 'JetBrains Mono', monospace;
      }

      .card-unit {
        font-size: 0.85rem;
        color: #64748b;
        font-weight: 500;
      }

      /* Console / System Messages */
      .console-card {
        background: rgba(15, 23, 42, 0.7);
        border: 1px solid rgba(255, 255, 255, 0.08);
        border-radius: 18px;
        padding: 1.5rem;
        font-family: 'JetBrains Mono', monospace;
        backdrop-filter: blur(12px);
        box-shadow: 0 4px 20px rgba(0, 0, 0, 0.25);
      }

      .console-card h3 {
        font-size: 0.85rem;
        color: #cbd5e1;
        margin-bottom: 1rem;
        text-transform: uppercase;
        letter-spacing: 0.08em;
        border-bottom: 1px solid rgba(255, 255, 255, 0.08);
        padding-bottom: 0.6rem;
        display: flex;
        align-items: center;
        gap: 0.5rem;
      }

      .console-row {
        display: flex;
        margin-bottom: 0.6rem;
        font-size: 0.875rem;
        border-bottom: 1px dashed rgba(255, 255, 255, 0.05);
        padding-bottom: 0.4rem;
      }

      .console-row:last-child {
        margin-bottom: 0;
        border-bottom: none;
        padding-bottom: 0;
      }

      .console-label {
        color: #818cf8;
        min-width: 140px;
        font-weight: 600;
      }

      .console-text {
        color: #34d399;
        word-break: break-all;
      }

      /* Panel Cards */
      .panel-card {
        background: rgba(15, 23, 42, 0.55);
        border: 1px solid rgba(255, 255, 255, 0.08);
        border-radius: 18px;
        padding: 1.5rem;
        backdrop-filter: blur(14px);
        -webkit-backdrop-filter: blur(14px);
        box-shadow: 0 4px 20px rgba(0, 0, 0, 0.2);
      }

      .panel-card h2 {
        margin-bottom: 1.25rem;
      }

      /* Config Table Styling */
      .table-container {
        overflow-x: auto;
        border-radius: 12px;
        border: 1px solid rgba(255, 255, 255, 0.06);
        margin-bottom: 1.25rem;
      }

      #customers {
        width: 100%%;
        border-collapse: collapse;
        font-size: 0.85rem;
        min-width: 720px;
      }

      #customers th, #customers td {
        padding: 0.75rem 0.85rem;
        text-align: left;
        border-bottom: 1px solid rgba(255, 255, 255, 0.06);
      }

      #customers th {
        background-color: rgba(30, 41, 59, 0.5);
        color: #94a3b8;
        font-weight: 700;
        text-transform: uppercase;
        font-size: 0.725rem;
        letter-spacing: 0.06em;
      }

      #customers th:nth-child(1),
      #customers td:nth-child(1) {
        white-space: nowrap;
        font-weight: 600;
      }

      #customers th:nth-child(4),
      #customers td:nth-child(4) {
        min-width: 250px;
        width: 38%%;
      }

      #customers th:nth-child(5),
      #customers td:nth-child(5),
      #customers th:nth-child(6),
      #customers td:nth-child(6) {
        width: 1%%;
        white-space: nowrap;
      }

      #customers tr {
        transition: background-color 0.2s ease;
      }

      #customers tbody tr:hover {
        background-color: rgba(255, 255, 255, 0.03);
      }

      #customers td label {
        font-weight: 600;
        color: #818cf8;
        font-family: 'JetBrains Mono', monospace;
      }

      .desc {
        font-size: 0.75rem;
        color: #64748b;
        line-height: 1.35;
      }

      /* Inputs and Buttons styling */
      input {
        background-color: rgba(30, 41, 59, 0.6);
        border: 1px solid rgba(255, 255, 255, 0.12);
        color: #f8fafc;
        padding: 0.45rem 0.75rem;
        border-radius: 8px;
        font-family: 'Inter', system-ui, sans-serif;
        font-size: 0.825rem;
        transition: all 0.2s ease;
        outline: none;
        width: 100%%;
      }

      #customers td input {
        min-width: 230px;
        width: 100%%;
        font-family: 'JetBrains Mono', monospace;
      }

      input:focus {
        border-color: #818cf8;
        box-shadow: 0 0 0 3px rgba(99, 102, 241, 0.25);
        background-color: rgba(15, 23, 42, 0.8);
      }

      .btn {
        border: none;
        color: #ffffff;
        padding: 0.55rem 1.1rem;
        border-radius: 8px;
        font-weight: 600;
        font-size: 0.825rem;
        cursor: pointer;
        transition: all 0.2s ease;
        display: inline-flex;
        align-items: center;
        justify-content: center;
        gap: 0.4rem;
        box-shadow: 0 2px 8px rgba(0, 0, 0, 0.2);
        text-decoration: none;
      }

      .btn-primary {
        background: linear-gradient(135deg, #4f46e5 0%%, #6366f1 100%%);
        border: 1px solid rgba(255, 255, 255, 0.1);
      }

      .btn-primary:hover {
        background: linear-gradient(135deg, #4338ca 0%%, #4f46e5 100%%);
        transform: translateY(-2px);
        box-shadow: 0 6px 16px rgba(79, 70, 229, 0.4);
      }

      .btn-success {
        background: linear-gradient(135deg, #059669 0%%, #10b981 100%%);
        border: 1px solid rgba(255, 255, 255, 0.1);
      }

      .btn-success:hover {
        background: linear-gradient(135deg, #047857 0%%, #059669 100%%);
        transform: translateY(-2px);
        box-shadow: 0 6px 16px rgba(16, 185, 129, 0.4);
      }

      .btn-set {
        background: linear-gradient(135deg, #2563eb 0%%, #3b82f6 100%%);
        color: #fff;
        padding: 0.35rem 0.75rem;
        font-size: 0.775rem;
      }

      .btn-set:hover {
        background: linear-gradient(135deg, #1d4ed8 0%%, #2563eb 100%%);
      }

      .btn-rm {
        background: rgba(239, 68, 68, 0.15);
        color: #fca5a5;
        border: 1px solid rgba(239, 68, 68, 0.3);
        padding: 0.35rem 0.75rem;
        font-size: 0.775rem;
      }

      .btn-rm:hover {
        background: rgba(239, 68, 68, 0.3);
        color: #fff;
      }

      .btn-danger {
        background: linear-gradient(135deg, #dc2626 0%%, #ef4444 100%%);
        border: 1px solid rgba(255, 255, 255, 0.1);
      }

      .btn-danger:hover {
        background: linear-gradient(135deg, #b91c1c 0%%, #dc2626 100%%);
        transform: translateY(-2px);
        box-shadow: 0 6px 16px rgba(239, 68, 68, 0.4);
      }

      .btn-warning {
        background: linear-gradient(135deg, #d97706 0%%, #f59e0b 100%%);
        border: 1px solid rgba(255, 255, 255, 0.1);
      }

      .btn-warning:hover {
        background: linear-gradient(135deg, #b45309 0%%, #d97706 100%%);
        transform: translateY(-2px);
      }

      .action-row {
        margin-bottom: 1.25rem;
        padding-bottom: 1.25rem;
        border-bottom: 1px solid rgba(255, 255, 255, 0.06);
      }

      .action-row:last-child {
        margin-bottom: 0;
        padding-bottom: 0;
        border-bottom: none;
      }

      .action-row h3 {
        font-size: 0.9rem;
        font-weight: 600;
        color: #e2e8f0;
        margin-bottom: 0.6rem;
      }

      .input-group {
        display: flex;
        gap: 0.6rem;
        flex-wrap: wrap;
      }

      .input-group input {
        flex: 1;
        min-width: 120px;
      }

      #newconfigname {
        flex: 1;
        min-width: 160px;
      }

      #newvalue {
        flex: 2;
        min-width: 240px;
        font-family: 'JetBrains Mono', monospace;
      }

      .danger-zone {
        background: rgba(239, 68, 68, 0.06);
        border: 1px dashed rgba(239, 68, 68, 0.35);
        padding: 1.25rem;
        border-radius: 12px;
        margin-top: 1rem;
      }

      .danger-zone h3 {
        color: #fca5a5;
        margin-bottom: 0.75rem;
      }

      /* Toast Notification */
      #toast {
        position: fixed;
        bottom: 2rem;
        right: 2rem;
        background: rgba(15, 23, 42, 0.9);
        border: 1px solid #818cf8;
        color: #f8fafc;
        padding: 0.85rem 1.5rem;
        border-radius: 12px;
        box-shadow: 0 10px 30px rgba(0, 0, 0, 0.5);
        backdrop-filter: blur(16px);
        transform: translateY(100px);
        opacity: 0;
        transition: all 0.3s cubic-bezier(0.4, 0, 0.2, 1);
        z-index: 1000;
        font-weight: 500;
        display: flex;
        align-items: center;
        gap: 0.6rem;
      }

      #toast.show {
        transform: translateY(0);
        opacity: 1;
      }
    </style>

    <script>
      function showToast(msg) {
        var t = document.getElementById("toast");
        if (t) {
          t.innerText = msg;
          t.classList.add("show");
          setTimeout(() => { t.classList.remove("show"); }, 3000);
        }
      }

      function deleteallconfig() {
        if (confirm("Reset all device configurations to default?")) {
          var xhr = new XMLHttpRequest();
          xhr.open("GET", "/resetconfig", true);
          xhr.addEventListener("readystatechange", () => {
            if (xhr.readyState === 4 && xhr.status === 200) {
              showToast("Configurations reset!");
              setTimeout(() => location.reload(), 1000);
            }
          });
          xhr.send();
        }
      }

      function remove(config) {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", "/removeconfig?configname=" + config, true);
        xhr.addEventListener("readystatechange", () => {
          if (xhr.readyState === 4 && xhr.status === 200) {
            showToast("Removed: " + config);
            setTimeout(() => location.reload(), 800);
          }
        });
        xhr.send();
      }

      function add() {
        var input = document.getElementById("newconfigname");
        var value = document.getElementById("newvalue");
        if (!input.value) return;

        var xhr = new XMLHttpRequest();
        xhr.open(
          "GET",
          "/setconfig?configname=" + encodeURIComponent(input.value) + "&value=" + encodeURIComponent(value.value),
          true
        );
        xhr.addEventListener("readystatechange", () => {
          if (xhr.readyState === 4 && xhr.status === 200) {
            showToast("Added: " + input.value);
            var o = JSON.parse(xhr.responseText);
            var t = document.getElementById("customers");
            if (t) {
              var row = t.insertRow();
              row.innerHTML =
                "<td>" + o.setconfig + "</td><td class=\"desc\">Custom key</td><td><label class=\"val\" id=\"" + o.setconfig + "value\">" + o.value + "</label></td><td><input id=\"" + o.setconfig + "\" value=\"" + o.value + "\"></td><td><button class=\"btn btn-set\" type=\"button\" onClick=\"setvalue(this,'" + o.setconfig + "','" + o.value + "')\">Save</button></td><td><button class=\"btn btn-rm\" type=\"button\" onClick=\"remove('" + o.setconfig + "')\">Del</button></td>";
            }
            input.value = "";
            value.value = "";
          }
        });
        xhr.send();
      }

      function setvalue(element, configname, value) {
        var input = document.getElementById(configname);
        var xhr = new XMLHttpRequest();
        xhr.open(
          "GET",
          "/setconfig?configname=" + configname + "&value=" + encodeURIComponent(input.value),
          true
        );
        xhr.addEventListener("readystatechange", () => {
          if (xhr.readyState === 4 && xhr.status === 200) {
            var o = JSON.parse(xhr.responseText);
            var showvalue = document.getElementById(configname + "value");
            if (showvalue) showvalue.innerHTML = o.value;
            showToast("Saved " + configname);
          }
        });
        xhr.send();
      }

      function findair() {
        fetch('/findair').then(r => r.json()).then(data => {
          showToast("Air Dry calibrated: " + data.airvalue);
        });
      }

      function findwet() {
        fetch('/findwet').then(r => r.json()).then(data => {
          showToast("Wet Water calibrated: " + data.wetvalue);
        });
      }

      function findsoi() {
        fetch('/findsoi').then(r => r.json()).then(data => {
          showToast("Auto Soil finding started...");
        });
      }

      function restartDevice() {
        if (!confirm("Restart device now?")) return;
        fetch("/restart");
        showToast("Restarting device...");
      }

      setInterval(() => {
        var xhr = new XMLHttpRequest();
        xhr.open("GET", "/", true);
        xhr.addEventListener("readystatechange", () => {
          if (xhr.readyState === 4 && xhr.status === 200) {
            var o = JSON.parse(xhr.responseText);

            var uptime = document.getElementById("uptime");
            if (uptime && o.uptime !== undefined) uptime.innerHTML = o.uptime + "s";

            var version = document.getElementById("version");
            if (version && o.version !== undefined) version.innerHTML = o.version;

            var heap = document.getElementById("heap");
            if (heap && o.heap !== undefined) heap.innerHTML = o.heap + " B";

            var name = document.getElementById("name");
            if (name && o.name !== undefined) name.innerHTML = o.name;

            var t = document.getElementById("t");
            if (t && o.t !== undefined) t.innerHTML = o.t;

            var h = document.getElementById("h");
            if (h && o.h !== undefined) h.innerHTML = o.h;

            var a0 = document.getElementById("a0");
            if (a0 && o.a0 !== undefined) a0.innerHTML = o.a0;

            var d1 = document.getElementById("d1");
            if (d1 && o.d1 !== undefined) d1.innerHTML = o.d1 ? "HIGH" : "LOW";

            var d2 = document.getElementById("d2");
            if (d2 && o.d2 !== undefined) d2.innerHTML = o.d2 ? "HIGH" : "LOW";

            var d5 = document.getElementById("d5");
            if (d5 && o.d5 !== undefined) d5.innerHTML = o.d5 ? "HIGH" : "LOW";

            var d6 = document.getElementById("d6");
            if (d6 && o.d6 !== undefined) d6.innerHTML = o.d6 ? "HIGH" : "LOW";

            var d7 = document.getElementById("d7");
            if (d7 && o.d7 !== undefined) d7.innerHTML = o.d7 ? "HIGH" : "LOW";

            var d8 = document.getElementById("d8");
            if (d8 && o.d8 !== undefined) d8.innerHTML = o.d8 ? "HIGH" : "LOW";

            var message = document.getElementById("message");
            if (message && o.message !== undefined) message.innerHTML = o.message;

            var fulldate = document.getElementById("fulldate");
            if (fulldate && o.fulldate !== undefined) fulldate.innerHTML = o.fulldate;
          }
        });
        xhr.send();
      }, 500);
    </script>
  </head>
  <body>
    <div id="toast">✨ Action complete</div>
    <div class="dashboard-container">
      <header class="dashboard-header">
        <div class="header-main">
          <div class="header-title-group">
            <h1>D1IO Telemetry & Control</h1>
            <span class="status-badge pulse">Live System</span>
          </div>
          <div class="nav-links">
            <a href="/logs" class="btn btn-primary">📋 Event Logs</a>
            <a href="/" class="btn btn-primary" style="background: rgba(255,255,255,0.08);">⚡ Raw Status JSON</a>
          </div>
        </div>
        <div class="header-meta">
          <div class="meta-item">
            <span class="meta-label">Device Name</span>
            <span class="meta-val" id="name">D1IO</span>
          </div>
          <div class="meta-item">
            <span class="meta-label">Firmware</span>
            <span class="meta-val" id="version">139</span>
          </div>
          <div class="meta-item">
            <span class="meta-label">System Uptime</span>
            <span class="meta-val" id="uptime">0s</span>
          </div>
          <div class="meta-item">
            <span class="meta-label">Free Heap</span>
            <span class="meta-val" id="heap">0 B</span>
          </div>
        </div>
      </header>

      <main class="dashboard-content">
        <!-- Left Side: Live Telemetry Grid -->
        <section class="telemetry-section">
          <h2>Live Telemetry</h2>
          <div class="readings-grid">
            <div class="reading-card accent-blue">
              <div class="card-icon">🌡️</div>
              <div class="card-label">Temperature</div>
              <div class="card-value"><span id="t">0</span><span class="card-unit">°C</span></div>
            </div>
            <div class="reading-card accent-green">
              <div class="card-icon">💧</div>
              <div class="card-label">Humidity / Soil</div>
              <div class="card-value"><span id="h">0</span><span class="card-unit">%%</span></div>
            </div>
            <div class="reading-card accent-purple">
              <div class="card-icon">📡</div>
              <div class="card-label">Analog Input (A0)</div>
              <div class="card-value"><span id="a0">0</span></div>
            </div>
            <div class="reading-card accent-orange">
              <div class="card-icon">🔌</div>
              <div class="card-label">D1 / D2 Relays</div>
              <div class="card-value"><span id="d1">LOW</span> / <span id="d2">LOW</span></div>
            </div>
            <div class="reading-card accent-indigo">
              <div class="card-icon">⚡</div>
              <div class="card-label">D5 / D6 Relays</div>
              <div class="card-value"><span id="d5">LOW</span> / <span id="d6">LOW</span></div>
            </div>
            <div class="reading-card accent-blue">
              <div class="card-icon">💡</div>
              <div class="card-label">D7 / D8 Relays</div>
              <div class="card-value"><span id="d7">LOW</span> / <span id="d8">LOW</span></div>
            </div>
          </div>

          <!-- Message Console -->
          <div class="console-card">
            <h3>System Status & Time</h3>
            <div class="console-row">
              <span class="console-label">Status Message:</span>
              <span class="console-text" id="message">System Ready</span>
            </div>
            <div class="console-row">
              <span class="console-label">Device Date:</span>
              <span class="console-text" id="fulldate">-</span>
            </div>
          </div>
        </section>

        <!-- Right Side: Configuration & Controls -->
        <section class="control-section">
          <div class="panel-card">
            <h2>Device Parameters</h2>
            <div class="table-container">
              <table id="customers">
                <thead>
                  <tr>
                    <th>Parameter</th>
                    <th>Description</th>
                    <th>Value</th>
                    <th>New Value</th>
                    <th></th>
                    <th></th>
                  </tr>
                </thead>
                <tbody>
                  %CONFIG%
                </tbody>
              </table>
            </div>

            <!-- Add key toolbar -->
            <div class="action-row">
              <h3>Add Configuration Key</h3>
              <div class="input-group">
                <input id="newconfigname" placeholder="Key name (e.g. logslots)" type="text">
                <input id="newvalue" placeholder="Value" type="text">
                <button class="btn btn-success" type="button" onClick="add()">+ Add</button>
              </div>
            </div>

            <!-- Soil Calibration -->
            <div class="action-row">
              <h3>Soil Sensor Calibration</h3>
              <div class="input-group">
                <button class="btn btn-warning" type="button" onClick="findair()">Dry Air Cal</button>
                <button class="btn btn-warning" type="button" onClick="findwet()">Water Cal</button>
                <button class="btn btn-primary" type="button" onClick="findsoi()">Auto Find Soil</button>
              </div>
            </div>

            <!-- Danger Zone -->
            <div class="danger-zone">
              <h3>Danger Zone</h3>
              <div class="input-group">
                <button class="btn btn-danger" type="button" onClick="deleteallconfig()">Reset All Config</button>
                <button class="btn btn-danger" type="button" onClick="restartDevice()">Restart Device</button>
              </div>
            </div>
          </div>
        </section>
      </main>
    </div>
  </body>
</html>
)rawliteral";

const char logs_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
  <head>
    <meta charset="UTF-8" />
    <title>System Event Logs</title>
    <meta name="viewport" content="width=device-width, initial-scale=1" />
    <style>
      @import url('https://fonts.googleapis.com/css2?family=Inter:wght@400;600;700&family=JetBrains+Mono:wght@400;500&display=swap');

      * { box-sizing: border-box; margin: 0; padding: 0; }

      body {
        font-family: 'Inter', system-ui, sans-serif;
        background-color: #060913;
        color: #f8fafc;
        min-height: 100vh;
        padding: 2rem 1rem;
      }

      .container { max-width: 960px; margin: 0 auto; }

      .header {
        display: flex;
        justify-content: space-between;
        align-items: center;
        margin-bottom: 1.5rem;
        background: rgba(15, 23, 42, 0.65);
        padding: 1.25rem 1.75rem;
        border-radius: 16px;
        border: 1px solid rgba(255, 255, 255, 0.08);
      }

      h1 {
        font-size: 1.5rem;
        font-weight: 700;
        background: linear-gradient(135deg, #818cf8, #c084fc);
        -webkit-background-clip: text;
        -webkit-text-fill-color: transparent;
      }

      .info-bar {
        font-family: 'JetBrains Mono', monospace;
        font-size: 0.8rem;
        color: #94a3b8;
        margin-bottom: 1rem;
      }

      .btn {
        background: linear-gradient(135deg, #4f46e5, #6366f1);
        color: #fff;
        padding: 0.5rem 1rem;
        border-radius: 8px;
        text-decoration: none;
        font-size: 0.85rem;
        font-weight: 600;
        border: none;
        cursor: pointer;
      }

      .btn-danger {
        background: linear-gradient(135deg, #dc2626, #ef4444);
      }

      .log-card {
        background: rgba(15, 23, 42, 0.55);
        border: 1px solid rgba(255, 255, 255, 0.08);
        border-radius: 16px;
        padding: 1.25rem;
        backdrop-filter: blur(12px);
      }

      table { width: 100%%; border-collapse: collapse; font-family: 'JetBrains Mono', monospace; font-size: 0.85rem; }
      th, td { padding: 0.75rem 0.85rem; text-align: left; border-bottom: 1px solid rgba(255, 255, 255, 0.06); }
      th { background: rgba(30, 41, 59, 0.5); color: #94a3b8; font-weight: 600; text-transform: uppercase; font-size: 0.725rem; }

      .c { color: #34d399; font-weight: 600; }
      .o { color: #60a5fa; font-weight: 600; }
      .s { color: #a7f3d0; font-weight: 600; }
      .h { color: #c084fc; font-weight: 600; }
      .t { color: #fbbf24; font-weight: 600; }
      .e { color: #f87171; font-weight: 600; }
    </style>
  </head>
  <body>
    <div class="container">
      <header class="header">
        <h1>System Event Logs</h1>
        <div style="display:flex; gap:0.5rem;">
          <a href="/setconfigwww" class="btn">← Back to Dashboard</a>
          <button class="btn btn-danger" onclick="clearLogs()">Clear Logs</button>
        </div>
      </header>
      <div class="info-bar" id="info">Loading log buffer...</div>
      <div class="log-card">
        <table>
          <thead>
            <tr>
              <th>Uptime (s)</th>
              <th>Type</th>
              <th>Code</th>
              <th>Message</th>
            </tr>
          </thead>
          <tbody id="rows"></tbody>
        </table>
      </div>
    </div>
    <script>
      function logClass(t){
        if(t==='checkin') return 'c';
        if(t==='ota') return 'o';
        if(t==='soi') return 's';
        if(t==='sht') return 'h';
        if(t==='task') return 't';
        return 'e';
      }
      function loadLogs(){
        fetch('/logs.json').then(r => r.json()).then(o => {
          var h='', logs = Array.isArray(o.logs) ? o.logs : [];
          for(var i=0; i<logs.length; i++){
            var x = logs[i];
            h += '<tr><td>' + x.t + '</td><td class="' + logClass(x.type) + '">' + x.type + '</td><td>' + x.code + '</td><td>' + x.msg + '</td></tr>';
          }
          document.getElementById('rows').innerHTML = h || '<tr><td colspan="4" style="color:#64748b; text-align:center;">(no logs available)</td></tr>';
          var cnt = (o.count!=null) ? o.count : logs.length;
          var mx = (o.max!=null) ? o.max : '?';
          var hp = (o.heap!=null) ? o.heap : '?';
          var ver = (o.version!=null && o.version!=='') ? o.version : '?';
          document.getElementById('info').innerHTML = 'Firmware v' + ver + ' &mdash; Count: ' + cnt + ' / ' + mx + ' &mdash; Free Heap: ' + hp + ' B &mdash; Updated: ' + new Date().toLocaleTimeString();
        }).catch(err => {
          document.getElementById('info').innerHTML = 'Log fetch failed';
        });
      }
      function clearLogs(){
        fetch('/logs/clear').then(loadLogs);
      }
      loadLogs();
      setInterval(loadLogs, 3000);
    </script>
  </body>
</html>
)rawliteral";

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html><head>
  <title>ESP WIFI Config</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  </head><body>
  <form action="/get">
    SSID: <input type="text" name="ssid">
    PASSWORD: <input type="password" name="password">
    <input type="submit" value="Submit">
  </form><br>
</body></html>)rawliteral";

#endif