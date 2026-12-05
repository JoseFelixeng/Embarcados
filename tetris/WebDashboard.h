#ifndef WEB_DASHBOARD_H
#define WEB_DASHBOARD_H

#include <DNSServer.h>
#include <WebServer.h>
#include "Config.h"
#include "Ranking.h"
#include "TetrisGame.h"

class WebDashboard {
public:
  WebDashboard();
  void begin(const TetrisGame* game, const Ranking* ranking);
  void update();

private:
  WebServer         server_;
  DNSServer         dnsServer_;
  const TetrisGame* game_    = nullptr;
  const Ranking*    ranking_ = nullptr;

  void handleRoot();
  void handleState();
  void handleNotFound();
  static const char* stateToString(GameState state);
};

#endif // WEB_DASHBOARD_H
