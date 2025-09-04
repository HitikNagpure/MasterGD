# Simple CMS for E‑Ink Content (Flask)

This is a tiny, beginner‑friendly CMS to manage **Jokes / Riddles / News** and expose them via a **JSON API** your ESP32 can call.

## 1) Prerequisites
- Python 3.10+ installed
- Windows PowerShell or macOS/Linux terminal

## 2) Setup
```powershell
cd eink_cms
python -m venv .venv
.\.venv\Scriptsctivate       # On macOS/Linux: source .venv/bin/activate
pip install -r requirements.txt
copy .env.example .env         # macOS/Linux: cp .env.example .env
```
Open `.env` and set:
- `FLASK_SECRET_KEY` = any long random string
- `ADMIN_USERNAME` / `ADMIN_PASSWORD` = your login

## 3) Run
```powershell
python app.py
```
Visit http://127.0.0.1:5000

## 4) API Endpoints (for ESP32)
- Latest item in a category:
  - `GET /api/v1/latest?category=joke`   (or `riddle`, `news`)
- Random item in a category:
  - `GET /api/v1/random?category=joke`

**Example JSON response**
```json
{
  "id": 3,
  "category": "joke",
  "title": "Joke of the day",
  "body": "Why don't skeletons fight each other? They don't have the guts.",
  "created_at": "2025-09-04T12:34:56"
}
```

## 5) ESP32 Example (HTTPClient)
```cpp
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "YOUR_WIFI";
const char* pass = "YOUR_PASS";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi connected");

  HTTPClient http;
  http.begin("http://YOUR_PC_IP:5000/api/v1/latest?category=joke"); // replace with your PC IP
  int code = http.GET();
  if (code == 200) {
    String payload = http.getString();
    Serial.println(payload);
    // Parse JSON or just display on e‑ink as text
  } else {
    Serial.printf("HTTP error: %d\n", code);
  }
  http.end();
}

void loop(){}
```

## 6) Notes
- Database is `sqlite` file `cms.db` auto‑created in the project folder.
- Admin login is a single user (from `.env`), simple session login (no sign‑up).
- For production, deploy to a server (Render, Railway, etc.) and set a strong secret/password.
