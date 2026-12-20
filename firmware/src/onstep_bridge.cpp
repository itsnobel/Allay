#include "onstep_bridge.h"
#include "config.h"
#include <WiFi.h>
#include <HardwareSerial.h>

namespace {
  HardwareSerial OnStepSerial(1);
  WiFiServer server(ONSTEP_PORT);
  WiFiClient client;
  bool enabled = true;
  uint8_t buf[256];
}

void onstepBridgeInit() {
  OnStepSerial.setRxBufferSize(1024);
  OnStepSerial.begin(ONSTEP_BAUD, SERIAL_8N1, ONSTEP_RX_PIN, ONSTEP_TX_PIN);
  server.begin();
  server.setNoDelay(true);
}

void onstepBridgeSetEnabled(bool en) {
  enabled = en;
  if (!enabled && client) {
    client.stop();
  }
}

bool onstepBridgeIsEnabled() { return enabled; }
bool onstepBridgeHasClient() { return enabled && client && client.connected(); }

void onstepBridgeSendCommand(const char* cmd) {
  if (enabled && cmd) {
    OnStepSerial.print(cmd);
  }
}

void onstepBridgePoll() {
  if (!enabled) return;

  if (server.hasClient()) {
    if (client) client.stop();
    client = server.available();
    if (client) client.setNoDelay(true);
  }

  if (client && client.connected()) {
    int n = client.available();
    if (n > 0) {
      if (n > (int)sizeof(buf)) n = sizeof(buf);
      int r = client.read(buf, n);
      if (r > 0) OnStepSerial.write(buf, r);
    }
  }

  int u = OnStepSerial.available();
  if (u > 0) {
    if (u > (int)sizeof(buf)) u = sizeof(buf);
    int r = OnStepSerial.read(buf, u);
    if (r > 0 && client && client.connected()) {
      client.write(buf, r);
    }
  }
}
