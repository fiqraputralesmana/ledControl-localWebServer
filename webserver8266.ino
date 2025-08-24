#include <ESP8266WiFi.h>

// Ganti dengan SSID & Password WiFi kamu
const char* ssid = "UBAH SSID WIFI KAMU DISINI";
const char* password = "UBAH PASSWORD WIFI KAMU DISINI";

WiFiServer server(80);

const int ledPin = 2; // GPIO2 = D4
bool ledState = false;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Terhubung!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String req = client.readStringUntil('\r');
  client.flush();

  if (req.indexOf("/ON") != -1) {
    ledState = true;
    digitalWrite(ledPin, HIGH);
  } else if (req.indexOf("/OFF") != -1) {
    ledState = false;
    digitalWrite(ledPin, LOW);
  }

  // Kirim HTML
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();

  client.println("<!DOCTYPE html><html lang='en'><head>");
  client.println("<meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>");
  client.println("<title>Saklar Lampu ESP8266</title>");
  
  // CSS
  client.println("<style>"
  "*{margin:0;padding:0;box-sizing:border-box;}"
  ".kabel{width:12px;height:100px;background:black;position:absolute;left:80px;}"
  ".fitingLampu{position:absolute;top:100px;left:-115px;width:400px;height:150px;z-index:99;transform:skewX(25deg);background:black;border-top-right-radius:30px;}"
  ".lampuON{width:90px;height:90px;background:rgb(255,221,0);position:absolute;z-index:80;top:200px;left:50px;border-radius:100px;}"
  ".lampuOFF{width:90px;height:90px;background:rgb(180,180,180);position:absolute;z-index:80;top:200px;left:50px;border-radius:100px;}"
  ".cahayaON{position:absolute;top:250px;left:-125px;width:515px;height:300px;z-index:90;transform:skewX(25deg);background:linear-gradient(rgba(255,255,0,0.445),rgba(255,255,0,0.012));}"
  ".cahayaOFF{position:absolute;top:250px;left:-125px;width:515px;height:300px;z-index:90;transform:skewX(25deg);}"
  ".kabelSwitch{width:2px;height:100px;background:black;z-index:91;position:absolute;top:200px;left:200px;}"
  "button{width:30px;height:60px;z-index:93;position:absolute;top:300px;left:186px;border-radius:30px;border:1px solid transparent;}"
  "button.on{background:rgb(255,221,0);}button.off{background:rgba(203,203,203,0.56);}"
  "button.on::after{content:'';width:20px;height:20px;background:black;border-radius:30px;position:absolute;bottom:4px;left:4px;z-index:94;}"
  "button.off::before{content:'';width:20px;height:20px;background:black;border-radius:30px;top:4px;left:4px;position:absolute;z-index:95;}"
  "</style></head><body>");

  client.println("<div class='kabel'></div>");
  client.println("<div class='fitingLampu'></div>");

  if (ledState) {
    client.println("<div id='lampu' class='lampuON'></div>");
    client.println("<div id='cahaya' class='cahayaON'></div>");
    client.println("<div class='kabelSwitch'></div>");
    client.println("<a href='/OFF'><button id='btnLampu' class='on'></button></a>");
  } else {
    client.println("<div id='lampu' class='lampuOFF'></div>");
    client.println("<div id='cahaya' class='cahayaOFF'></div>");
    client.println("<div class='kabelSwitch'></div>");
    client.println("<a href='/ON'><button id='btnLampu' class='off'></button></a>");
  }

  client.println("</body></html>");
}
