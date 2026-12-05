#ifndef WEB_PAGE_H
#define WEB_PAGE_H

#include <pgmspace.h>

// Gerado a partir de frontend/index.html, frontend/styles.css e frontend/app.js
static const char WEB_PAGE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Tetris ESP32</title>
  <style>
/* ==========================================================================
   Tetris ESP32 — Estilo Pixel Retrô (somente leitura, sem neon, sem scroll)
   ========================================================================== */

:root {
  --bg: #12141b;
  --cabinet: #1a1e29;
  --panel: #202533;
  --well: #10131a;
  --border: #3d465e;
  --border-light: #596584;
  --shadow: #07080c;

  --text: #eef1f7;
  --muted: #8f99b0;

  --red: #d93b3e;
  --red-hi: #f06568;
  --red-lo: #962225;
  --cell-off: #1e222e;

  --gold: #dfa832;
  --green: #4ba86f;
}

*, *::before, *::after {
  box-sizing: border-box;
}

html, body {
  margin: 0;
  height: 100%;
  background-color: var(--bg);
  background-image:
    linear-gradient(rgba(255, 255, 255, 0.025) 1px, transparent 1px),
    linear-gradient(90deg, rgba(255, 255, 255, 0.025) 1px, transparent 1px);
  background-size: 16px 16px;
  color: var(--text);
  font-family: "Courier New", "Consolas", "Lucida Console", ui-monospace, monospace;
  overflow: hidden;
  image-rendering: pixelated;
}

.viewport {
  height: 100dvh;
  width: 100%;
  padding: 16px;
  display: grid;
  place-items: center;
}

.cabinet {
  width: 100%;
  max-width: 700px;
  background: var(--cabinet);
  border: 3px solid var(--border);
  box-shadow: 6px 6px 0 var(--shadow);
  padding: 16px;
  display: flex;
  flex-direction: column;
  gap: 14px;
}

/* ---------------- Topo ---------------- */
.topbar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  padding-bottom: 12px;
  border-bottom: 3px solid var(--border);
}

.brand {
  display: flex;
  align-items: center;
  gap: 10px;
}

.brand-icon {
  display: grid;
  grid-template-columns: repeat(2, 9px);
  grid-template-rows: repeat(2, 9px);
  gap: 2px;
}

.brand-icon i {
  display: block;
  background: var(--red);
  border-top: 2px solid var(--red-hi);
  border-left: 2px solid var(--red-hi);
  border-right: 2px solid var(--red-lo);
  border-bottom: 2px solid var(--red-lo);
}

.brand-icon i:nth-child(2) {
  background: transparent;
  border: none;
}

.brand h1 {
  margin: 0;
  font-size: 1.1rem;
  font-weight: 800;
  letter-spacing: 0.12em;
  text-transform: uppercase;
}

.status-tag {
  padding: 4px 10px;
  font-size: 0.74rem;
  font-weight: 700;
  letter-spacing: 0.1em;
  border: 2px solid var(--green);
  color: var(--green);
  background: var(--well);
}

.status-tag[data-state="PAUSED"],
.status-tag[data-state="NAME_ENTRY"] {
  border-color: var(--gold);
  color: var(--gold);
}

.status-tag[data-state="GAME_OVER"] {
  border-color: var(--red);
  color: var(--red);
}

.status-tag[data-state="OFFLINE"] {
  border-color: var(--border-light);
  color: var(--muted);
}

/* ---------------- Grid ---------------- */
.board-grid {
  display: grid;
  grid-template-columns: 1.35fr 0.95fr;
  gap: 14px;
  align-items: stretch;
}

.left-col {
  display: flex;
  flex-direction: column;
  gap: 14px;
}

.bottom-row {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 14px;
}

/* ---------------- Painéis ---------------- */
.panel {
  background: var(--panel);
  border: 2px solid var(--border);
  box-shadow: 4px 4px 0 var(--shadow);
  padding: 12px;
  display: flex;
  flex-direction: column;
}

.panel-title {
  font-size: 0.74rem;
  font-weight: 700;
  letter-spacing: 0.14em;
  color: var(--muted);
  text-transform: uppercase;
}

/* ---------------- Pontuação (Dígitos Pixel Art 5x7) ---------------- */
.panel-score {
  gap: 10px;
}

.pixel-score {
  background: var(--well);
  border: 2px solid var(--border);
  padding: 14px 10px;
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 10px;
}

.px-digit {
  display: grid;
  grid-template-columns: repeat(5, 6px);
  grid-template-rows: repeat(7, 6px);
  gap: 2px;
}

.px-dot {
  width: 6px;
  height: 6px;
  background: #1a1f2b;
}

.px-dot.on {
  background: var(--text);
}

/* ---------------- Próxima Peça (sem título) ---------------- */
.panel-next {
  align-items: center;
  justify-content: center;
  padding: 12px;
}

.pixel-matrix {
  display: grid;
  grid-template-columns: repeat(4, 22px);
  grid-template-rows: repeat(4, 22px);
  gap: 4px;
  padding: 8px;
  background: var(--well);
  border: 2px solid var(--border);
}

.px-cell {
  width: 22px;
  height: 22px;
  background: var(--cell-off);
}

.px-cell.on {
  background: var(--red);
  border-top: 3px solid var(--red-hi);
  border-left: 3px solid var(--red-hi);
  border-right: 3px solid var(--red-lo);
  border-bottom: 3px solid var(--red-lo);
}

/* ---------------- Nível Compacto ---------------- */
.panel-level {
  justify-content: space-between;
  gap: 10px;
}

.level-top {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
  gap: 8px;
}

.level-num {
  font-size: 1.7rem;
  font-weight: 800;
  line-height: 1;
  color: var(--text);
}

.speed-blocks {
  display: grid;
  grid-template-columns: repeat(8, 1fr);
  gap: 3px;
  padding: 5px;
  background: var(--well);
  border: 2px solid var(--border);
}

.spd-blk {
  height: 12px;
  background: var(--cell-off);
}

.spd-blk.lvl-low { background: var(--green); }
.spd-blk.lvl-mid { background: var(--gold); }
.spd-blk.lvl-high { background: var(--red); }

.speed-ms {
  font-size: 0.78rem;
  color: var(--muted);
  text-align: right;
  letter-spacing: 0.06em;
}

/* ---------------- Ranking Top 4 Simplificado ---------------- */
.panel-ranking {
  gap: 10px;
}

.ranking-list {
  list-style: none;
  margin: 0;
  padding: 0;
  flex: 1 1 auto;
  display: flex;
  flex-direction: column;
  justify-content: space-between;
  gap: 6px;
}

.rank-row {
  display: grid;
  grid-template-columns: 28px 1fr auto;
  align-items: center;
  gap: 8px;
  padding: 8px 10px;
  background: var(--well);
  border: 2px solid var(--border);
  font-size: 0.86rem;
}

.rank-row.rank-1 {
  border-color: var(--gold);
}

.rank-pos {
  font-weight: 800;
  color: var(--muted);
}

.rank-row.rank-1 .rank-pos,
.rank-row.rank-1 .rank-score {
  color: var(--gold);
}

.rank-name {
  font-weight: 700;
  letter-spacing: 0.12em;
}

.rank-score {
  font-weight: 800;
  font-variant-numeric: tabular-nums;
}

.rank-row.empty .rank-name,
.rank-row.empty .rank-score {
  color: var(--muted);
  font-weight: 400;
}

/* ---------------- Modal Somente Leitura (3 Caracteres via Joystick) ---------------- */
.modal {
  position: fixed;
  inset: 0;
  background: rgba(8, 10, 14, 0.84);
  display: grid;
  place-items: center;
  padding: 16px;
  z-index: 10;
}

.modal.hidden {
  display: none;
}

.modal-box {
  width: 100%;
  max-width: 340px;
  background: var(--cabinet);
  border: 3px solid var(--gold);
  box-shadow: 6px 6px 0 var(--shadow);
  padding: 18px 16px;
  text-align: center;
}

.modal-tag {
  font-size: 0.74rem;
  font-weight: 800;
  letter-spacing: 0.12em;
  color: var(--gold);
}

.modal-score {
  margin: 8px 0 14px;
  font-size: 1.5rem;
  letter-spacing: 0.08em;
}

.entry-chars {
  display: flex;
  justify-content: center;
  gap: 12px;
  margin-bottom: 14px;
}

.entry-slot {
  width: 66px;
  padding: 8px 0;
  background: var(--well);
  border: 2px solid var(--border);
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 4px;
}

.entry-slot.active {
  border-color: var(--gold);
  background: #171b24;
}

.entry-arrow {
  font-size: 0.65rem;
  line-height: 1;
  color: transparent;
}

.entry-slot.active .entry-arrow {
  color: var(--gold);
}

.entry-letter {
  font-size: 2rem;
  font-weight: 800;
  line-height: 1;
  color: var(--text);
}

.entry-slot.active .entry-letter {
  color: var(--gold);
}

.modal-hint {
  margin: 0;
  font-size: 0.7rem;
  color: var(--muted);
  letter-spacing: 0.06em;
}

/* ---------------- Telas menores (celular) ---------------- */
@media (max-width: 640px) {
  .viewport { padding: 10px; }
  .cabinet { padding: 12px; gap: 10px; }
  .board-grid { grid-template-columns: 1fr; gap: 10px; }
  .px-digit { grid-template-columns: repeat(5, 5px); grid-template-rows: repeat(7, 5px); gap: 1px; }
  .px-dot { width: 5px; height: 5px; }
  .pixel-matrix { grid-template-columns: repeat(4, 18px); grid-template-rows: repeat(4, 18px); gap: 3px; }
  .px-cell { width: 18px; height: 18px; }
  .rank-row { padding: 6px 8px; font-size: 0.8rem; }
}

</style>
</head>
<body>
  <div class="viewport">
    <div class="cabinet">
      <!-- Cabeçalho simples -->
      <header class="topbar">
        <div class="brand">
          <span class="brand-icon" aria-hidden="true">
            <i></i><i></i><i></i><i></i>
          </span>
          <h1>TETRIS ESP32</h1>
        </div>
        <div id="gameStateBadge" class="status-tag" data-state="OFFLINE">
          <span id="gameStateText">AGUARDANDO</span>
        </div>
      </header>

      <!-- Conteúdo em 2 colunas compactas -->
      <main class="board-grid">
        <!-- Esquerda: Pontuação + (Próxima peça | Nível) -->
        <section class="left-col">
          <!-- Pontuação (apenas pontuação, em pixel) -->
          <div class="panel panel-score">
            <div class="panel-title">PONTUAÇÃO</div>
            <div id="pixelScore" class="pixel-score" aria-label="Pontuação atual"></div>
          </div>

          <!-- Próxima peça (sem texto) + Nível compacto -->
          <div class="bottom-row">
            <div class="panel panel-next" aria-label="Próxima peça">
              <div id="ledMatrixPreview" class="pixel-matrix"></div>
            </div>

            <div class="panel panel-level">
              <div class="level-top">
                <span class="panel-title">NÍVEL</span>
                <strong id="levelValue" class="level-num">-</strong>
              </div>
              <div id="speedBlocks" class="speed-blocks" aria-hidden="true"></div>
              <div id="gravityValue" class="speed-ms">-- ms</div>
            </div>
          </div>
        </section>

        <!-- Direita: Ranking Top 4 simplificado -->
        <aside class="panel panel-ranking">
          <div class="panel-title">TOP 4</div>
          <ol id="rankingList" class="ranking-list"></ol>
        </aside>
      </main>
    </div>
  </div>

  <!-- Modal somente leitura: espelha a seleção de 3 caracteres feita no joystick -->
  <div id="recordModal" class="modal hidden" role="dialog" aria-modal="true" aria-labelledby="modalTitle">
    <div class="modal-box">
      <div class="modal-tag">NOVO RECORDE &bull; <span id="pendingPosition">#1</span></div>
      <h2 id="modalTitle" class="modal-score"><span id="pendingScore">0</span> PTS</h2>

      <div id="entryChars" class="entry-chars" aria-label="Iniciais do jogador">
        <div class="entry-slot active">
          <span class="entry-arrow">&#9650;</span>
          <span class="entry-letter">A</span>
          <span class="entry-arrow">&#9660;</span>
        </div>
        <div class="entry-slot">
          <span class="entry-arrow">&#9650;</span>
          <span class="entry-letter">A</span>
          <span class="entry-arrow">&#9660;</span>
        </div>
        <div class="entry-slot">
          <span class="entry-arrow">&#9650;</span>
          <span class="entry-letter">A</span>
          <span class="entry-arrow">&#9660;</span>
        </div>
      </div>

      <p class="modal-hint">&uarr;&darr; LETRA &bull; &larr;&rarr; POSIÇÃO &bull; SW SALVAR</p>
    </div>
  </div>

  <script>
/**
 * Tetris ESP32 — Frontend (Estilo Pixel, 100% Somente Leitura)
 *
 * Consome apenas GET /api/state do ESP32.
 * O cadastro das 3 letras do Top 4 é feito exclusivamente pelo joystick
 * físico no ESP32 e espelhado ao vivo neste painel.
 */

(() => {
  const GRAVITY_START_MS = 580;
  const GRAVITY_STEP_MS = 45;
  const GRAVITY_MIN_MS = 90;
  const MAX_RANKING = 4;
  const POLL_INTERVAL_MS = 160;

  const FONT_5X7 = {
    "0": [0x0e, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0e],
    "1": [0x04, 0x0c, 0x04, 0x04, 0x04, 0x04, 0x0e],
    "2": [0x0e, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1f],
    "3": [0x1f, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0e],
    "4": [0x02, 0x06, 0x0a, 0x12, 0x1f, 0x02, 0x02],
    "5": [0x1f, 0x10, 0x1e, 0x01, 0x01, 0x11, 0x0e],
    "6": [0x06, 0x08, 0x10, 0x1e, 0x11, 0x11, 0x0e],
    "7": [0x1f, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08],
    "8": [0x0e, 0x11, 0x11, 0x0e, 0x11, 0x11, 0x0e],
    "9": [0x0e, 0x11, 0x11, 0x0f, 0x01, 0x02, 0x0c],
  };

  const PIECE_MASKS = [0x0f00, 0x6600, 0x4e00, 0x6c00, 0xc600, 0x8e00, 0x2e00];

  const EMPTY_RANKING = [
    { name: "", score: 0 },
    { name: "", score: 0 },
    { name: "", score: 0 },
    { name: "", score: 0 },
  ];

  const el = {
    gameStateBadge: document.getElementById("gameStateBadge"),
    gameStateText: document.getElementById("gameStateText"),
    pixelScore: document.getElementById("pixelScore"),
    ledMatrixPreview: document.getElementById("ledMatrixPreview"),
    levelValue: document.getElementById("levelValue"),
    speedBlocks: document.getElementById("speedBlocks"),
    gravityValue: document.getElementById("gravityValue"),
    rankingList: document.getElementById("rankingList"),
    recordModal: document.getElementById("recordModal"),
    pendingPosition: document.getElementById("pendingPosition"),
    pendingScore: document.getElementById("pendingScore"),
    entryChars: document.getElementById("entryChars"),
  };

  const appState = {
    state: "OFFLINE",
    score: 0,
    level: 0,
    gravityMs: 0,
    nextPiece: -1,
    ranking: EMPTY_RANKING.map((item) => ({ ...item })),
    nameEntry: {
      active: false,
      position: 0,
      score: 0,
      chars: "AAA",
      cursor: 0,
    },
  };

  function calcGravityMs(level) {
    if (level <= 0) return 0;
    const reduction = (level - 1) * GRAVITY_STEP_MS;
    if (reduction >= GRAVITY_START_MS) return GRAVITY_MIN_MS;
    return Math.max(GRAVITY_MIN_MS, GRAVITY_START_MS - reduction);
  }

  function initWidgets() {
    el.pixelScore.innerHTML = "";
    for (let d = 0; d < 6; d++) {
      const digit = document.createElement("div");
      digit.className = "px-digit";
      for (let p = 0; p < 35; p++) {
        const dot = document.createElement("span");
        dot.className = "px-dot";
        digit.appendChild(dot);
      }
      el.pixelScore.appendChild(digit);
    }

    el.ledMatrixPreview.innerHTML = "";
    for (let i = 0; i < 16; i++) {
      const cell = document.createElement("div");
      cell.className = "px-cell";
      el.ledMatrixPreview.appendChild(cell);
    }

    el.speedBlocks.innerHTML = "";
    for (let i = 0; i < 8; i++) {
      const blk = document.createElement("div");
      blk.className = "spd-blk";
      el.speedBlocks.appendChild(blk);
    }
  }

  function renderState() {
    const labels = {
      OFFLINE: "AGUARDANDO",
      PLAYING: "JOGANDO",
      LINE_CLEAR: "JOGANDO",
      PAUSED: "PAUSADO",
      GAME_OVER: "GAME OVER",
      NAME_ENTRY: "NOVO RECORDE",
    };
    let visualState = appState.state === "LINE_CLEAR" ? "PLAYING" : appState.state;
    if (appState.nameEntry && appState.nameEntry.active) {
      visualState = "NAME_ENTRY";
    }
    el.gameStateBadge.dataset.state = visualState;
    el.gameStateText.textContent = labels[visualState] || "AGUARDANDO";
  }

  function renderScore() {
    const safeScore = Math.min(999999, Math.max(0, Number(appState.score) || 0));
    const text = String(safeScore).padStart(6, "0");
    const digits = el.pixelScore.children;

    for (let i = 0; i < 6; i++) {
      const rows = FONT_5X7[text[i]] || FONT_5X7["0"];
      const dots = digits[i].children;
      for (let r = 0; r < 7; r++) {
        const bits = rows[r];
        for (let c = 0; c < 5; c++) {
          dots[r * 5 + c].classList.toggle("on", (bits & (0x10 >> c)) !== 0);
        }
      }
    }
  }

  function renderNextPiece() {
    const cells = el.ledMatrixPreview.children;
    const idx = appState.nextPiece;

    if (idx < 0 || idx >= PIECE_MASKS.length) {
      for (let i = 0; i < 16; i++) cells[i].classList.remove("on");
      return;
    }

    const mask = PIECE_MASKS[idx];
    const shiftDown = (mask & 0x00ff) === 0 ? 1 : 0;

    for (let r = 0; r < 4; r++) {
      for (let c = 0; c < 4; c++) {
        const srcRow = r - shiftDown;
        let on = false;
        if (srcRow >= 0 && srcRow < 4) {
          on = (mask & (0x8000 >> (srcRow * 4 + c))) !== 0;
        }
        cells[r * 4 + c].classList.toggle("on", on);
      }
    }
  }

  function renderLevel() {
    const blocks = el.speedBlocks.children;

    if (!appState.level || appState.level <= 0) {
      el.levelValue.textContent = "-";
      el.gravityValue.textContent = "-- ms";
      for (let i = 0; i < blocks.length; i++) blocks[i].className = "spd-blk";
      return;
    }

    const gravityMs = appState.gravityMs || calcGravityMs(appState.level);
    const ratio = (GRAVITY_START_MS - gravityMs) / (GRAVITY_START_MS - GRAVITY_MIN_MS);
    const active = Math.max(1, Math.min(8, Math.round(ratio * 8)));

    el.levelValue.textContent = String(appState.level);
    el.gravityValue.textContent = `${gravityMs} ms`;

    for (let i = 0; i < blocks.length; i++) {
      blocks[i].className = "spd-blk";
      if (i < active) {
        if (i < 3) blocks[i].classList.add("lvl-low");
        else if (i < 6) blocks[i].classList.add("lvl-mid");
        else blocks[i].classList.add("lvl-high");
      }
    }
  }

  function renderRanking() {
    el.rankingList.innerHTML = "";
    for (let idx = 0; idx < MAX_RANKING; idx++) {
      const pos = idx + 1;
      const entry = appState.ranking[idx] || { name: "", score: 0 };
      const isEmpty = !entry.score || entry.score <= 0;

      const li = document.createElement("li");
      li.className = `rank-row${!isEmpty && pos === 1 ? " rank-1" : ""}${isEmpty ? " empty" : ""}`;
      li.innerHTML = `
        <span class="rank-pos">${pos}º</span>
        <span class="rank-name"></span>
        <span class="rank-score">${isEmpty ? "---" : Number(entry.score).toLocaleString("pt-BR")}</span>
      `;
      li.querySelector(".rank-name").textContent = isEmpty ? "---" : (entry.name || "---");
      el.rankingList.appendChild(li);
    }
  }

  function renderNameEntry() {
    const ne = appState.nameEntry;
    if (!ne || !ne.active) {
      el.recordModal.classList.add("hidden");
      return;
    }

    el.pendingPosition.textContent = `#${ne.position || 1}`;
    el.pendingScore.textContent = Number(ne.score || 0).toLocaleString("pt-BR");

    const chars = String(ne.chars || "AAA").padEnd(3, "A");
    const slots = el.entryChars.children;
    for (let i = 0; i < 3; i++) {
      slots[i].classList.toggle("active", i === ne.cursor);
      slots[i].querySelector(".entry-letter").textContent = chars[i];
    }

    el.recordModal.classList.remove("hidden");
  }

  function renderAll() {
    renderState();
    renderScore();
    renderNextPiece();
    renderLevel();
    renderRanking();
    renderNameEntry();
  }

  let busy = false;
  async function pollEsp32() {
    if (window.location.protocol === "file:" || busy) return;
    busy = true;
    try {
      const res = await fetch("/api/state", { cache: "no-store" });
      if (!res.ok) throw new Error("HTTP " + res.status);
      const data = await res.json();

      appState.state = data.state || "PLAYING";
      appState.score = Number(data.score) || 0;
      appState.level = Number(data.level) || 1;
      appState.gravityMs = Number(data.gravityMs) || calcGravityMs(appState.level);
      appState.nextPiece = typeof data.nextPiece === "number" ? data.nextPiece : -1;
      appState.ranking = Array.isArray(data.ranking) ? data.ranking.slice(0, MAX_RANKING) : EMPTY_RANKING;
      appState.nameEntry = data.nameEntry || { active: false, position: 0, score: 0, chars: "AAA", cursor: 0 };

      renderAll();
    } catch (_) {
      appState.state = "OFFLINE";
      appState.nameEntry.active = false;
      renderState();
      renderNameEntry();
    } finally {
      busy = false;
    }
  }

  initWidgets();
  renderAll();

  if (window.location.protocol !== "file:") {
    pollEsp32();
    setInterval(pollEsp32, POLL_INTERVAL_MS);
  }
})();

</script>
</body>
</html>

)rawliteral";

#endif // WEB_PAGE_H