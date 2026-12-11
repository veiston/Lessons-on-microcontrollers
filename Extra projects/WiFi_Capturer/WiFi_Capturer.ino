/* Scans for nearby WiFi networks every 10s and prints them strongest first
with their name, signal strength, channel and encryption type. */

#include <WiFi.h>

const int SCAN_INTERVAL_MS = 10000;

/* Check what is the encryptionType of the WIFI */
const char* encryptionType(wifi_auth_mode_t auth) {
  switch (auth) {
    case WIFI_AUTH_OPEN:            return "Open";
    case WIFI_AUTH_WEP:             return "WEP";
    case WIFI_AUTH_WPA_PSK:         return "WPA";
    case WIFI_AUTH_WPA2_PSK:        return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:    return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2-Ent";
    case WIFI_AUTH_WPA3_PSK:        return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK:   return "WPA2/WPA3";
    default:                        return "Unknown";
  }
}

void scanNetworks() {
  int n = WiFi.scanNetworks();
  if (n < 0) {
    Serial.println("Scan failed");
    return;
  }

  Serial.println("\n--- WiFi Scan ---");
  Serial.print("Total networks found: ");
  Serial.println(n);

  if (n == 0) return;

  /* sort indices so strongest signal prints first */
  int idx[n];
  for (int i = 0; i < n; i++) idx[i] = i;
  for (int i = 0; i < n - 1; i++)
    for (int j = i + 1; j < n; j++)
      if (WiFi.RSSI(idx[j]) > WiFi.RSSI(idx[i])) {
        int tmp = idx[i]; idx[i] = idx[j]; idx[j] = tmp;
      }

  for (int i = 0; i < n; i++) {
    int k = idx[i];
    Serial.printf("%2d) %-32s  %4d dBm  Ch %2d  %s\n",
      i + 1,
      WiFi.SSID(k).c_str(),
      WiFi.RSSI(k),
      WiFi.channel(k),
      encryptionType(WiFi.encryptionType(k)));
  }

  WiFi.scanDelete();
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
  Serial.println("WiFi Capturer ready");
}

void loop() {
  scanNetworks();
  delay(SCAN_INTERVAL_MS);
}
