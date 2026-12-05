#include "WebDashboard.h"
#include <Arduino.h>
#include <WiFi.h>
#include <stdio.h>
#include "WebPage.h"

namespace {
const IPAddress AP_IP(192, 168, 4, 1);
const IPAddress AP_NETMASK(255, 255, 255, 0);
constexpr uint16_t DNS_PORT = 53;
} // namespace

WebDashboard::WebDashboard()
  : server_(WEB_SERVER_PORT) {}

const char* WebDashboard::stateToString(GameState state) {
  switch (state) {
    case STATE_PLAYING:    return "PLAYING";
    case STATE_LINE_CLEAR: return "LINE_CLEAR";
    case STATE_PAUSED:     return "PAUSED";
    case STATE_GAME_OVER:  return "GAME_OVER";
  }
  return "PLAYING";
}

void WebDashboard::begin(const TetrisGame* game, const Ranking* ranking) {
  game_    = game;
  ranking_ = ranking;

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(AP_IP, AP_IP, AP_NETMASK);
  WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASS, WIFI_AP_CHANNEL, 0, WIFI_AP_MAX_CONN);

  // Captive Portal: redireciona requisicoes DNS para o painel do Tetris
  dnsServer_.start(DNS_PORT, "*", AP_IP);

  server_.on("/", HTTP_GET, [this]() { handleRoot(); });
  server_.on("/api/state", HTTP_GET, [this]() { handleState(); });
  server_.onNotFound([this]() { handleNotFound(); });
  server_.begin();

  Serial.print("Wi-Fi AP iniciado: ");
  Serial.print(WIFI_AP_SSID);
  Serial.print(" | Senha: ");
  Serial.print(WIFI_AP_PASS);
  Serial.print(" | URL: http://");
  Serial.println(WiFi.softAPIP());
}

void WebDashboard::update() {
  dnsServer_.processNextRequest();
  server_.handleClient();
}

void WebDashboard::handleRoot() {
  server_.send_P(200, "text/html; charset=utf-8", WEB_PAGE_HTML);
}

void WebDashboard::handleState() {
  if (game_ == nullptr || ranking_ == nullptr) {
    server_.send(503, "application/json", "{\"error\":\"not_ready\"}");
    return;
  }

  char json[448];
  int pos = snprintf(
      json,
      sizeof(json),
      "{\"state\":\"%s\",\"score\":%lu,\"level\":%u,\"gravityMs\":%lu,\"nextPiece\":%u,\"ranking\":[",
      stateToString(game_->getState()),
      static_cast<unsigned long>(game_->getScore()),
      static_cast<unsigned int>(game_->getLevel()),
      static_cast<unsigned long>(game_->getGravityMs()),
      static_cast<unsigned int>(game_->getNextPiece()));

  for (uint8_t i = 0; i < RANKING_SIZE && pos > 0 && static_cast<size_t>(pos) < sizeof(json); ++i) {
    const RankEntry& e = ranking_->getEntry(i);
    pos += snprintf(
        json + pos,
        sizeof(json) - static_cast<size_t>(pos),
        "%s{\"name\":\"%s\",\"score\":%lu}",
        (i > 0) ? "," : "",
        e.name,
        static_cast<unsigned long>(e.score));
  }

  if (pos > 0 && static_cast<size_t>(pos) < sizeof(json)) {
    snprintf(
        json + pos,
        sizeof(json) - static_cast<size_t>(pos),
        "],\"nameEntry\":{\"active\":%s,\"position\":%u,\"score\":%lu,\"chars\":\"%s\",\"cursor\":%u}}",
        ranking_->isEnteringName() ? "true" : "false",
        static_cast<unsigned int>(ranking_->getPendingPosition()),
        static_cast<unsigned long>(ranking_->getPendingScore()),
        ranking_->getEntryChars(),
        static_cast<unsigned int>(ranking_->getCursor()));
  }

  server_.sendHeader("Cache-Control", "no-store");
  server_.send(200, "application/json", json);
}

void WebDashboard::handleNotFound() {
  server_.sendHeader("Location", "http://192.168.4.1/", true);
  server_.send(302, "text/plain", "");
}
