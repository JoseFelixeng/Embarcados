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
