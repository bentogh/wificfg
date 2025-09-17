#pragma once

const char* WIFI_CFG_PORTAL_HTML = R"rawliteral(
<!DOCTYPE html>
<html>
  <head>
    <meta charset="UTF-8">
    <title>ESP32-C3 Config</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
      body {
      font-family: sans-serif;
      text-align: center;
      margin-top: 50px;
      }
      input {
      padding: 10px;
      margin: 10px;
      width: 80%;
      max-width: 300px;
      }
      button {
      padding: 10px 20px;
      margin: 10px;
      }
      .box {
      border: 2px solid #444;
      padding: 20px;
      margin: 20px 0;
      border-radius: 16px;
      background-color: #f9f9f9;
      }
    </style>
  </head>
  <body>
    <div class="box">
      <h1>Configure WiFi</h1>
      <p>
        Current saved SSID is <strong>{saved_ssid}:{saved_pass}</strong>
      </p>
      <form action="/submitwf" method="POST">
        <input type="text" name="ssid" placeholder="SSID" required><br>
        <input type="text" name="password" placeholder="Password" required><br>
        <button type="submit">Save SSID & Password</button>
      </form>
    </div>
    <p> After saving the configuration, restart the device to exit.</p>
    <form action="/reset" method="post">
      <button type="submit">Restart</button>
    </form>
  </body>
</html>
)rawliteral";