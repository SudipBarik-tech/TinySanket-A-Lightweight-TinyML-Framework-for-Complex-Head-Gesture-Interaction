/**
 * TinySanket Interactive Showcase Controller
 * Handles live 60 FPS gesture simulation, trajectory canvas, tab switching, and lightboxes.
 */

// --- 1. Gesture Definitions & Kinematic Models ---
const GESTURES = {
  anti_clockwise: {
    name: "Anti-Clockwise Circle",
    icon: "↺",
    speed: "Normal / Smooth",
    duration: "1.05 s",
    feeling: "Rolling head counter-clockwise",
    action: "Rewind Video / Previous Track / Volume Down",
    fsm_path: ["IDLE", "MOTION_BURST", "CIRCULAR_PHASE_1", "CIRCULAR_PHASE_2", "TCA_GATE_PASS"],
    confidence: 97.4,
    trajectory: (t) => {
      // Circle: roll and pitch combined
      const angle = -t * Math.PI * 2;
      return {
        x: Math.cos(angle) * 55,
        y: Math.sin(angle) * 35,
        pitch: Math.sin(angle) * 15,
        yaw: Math.cos(angle) * 20,
        roll: -18 * Math.sin(angle)
      };
    }
  },
  clockwise: {
    name: "Clockwise Circle",
    icon: "🔄",
    speed: "Normal / Smooth",
    duration: "1.08 s",
    feeling: "Rolling head clockwise",
    action: "Fast-Forward / Next Track / Volume Up",
    fsm_path: ["IDLE", "MOTION_BURST", "CIRCULAR_PHASE_1", "CIRCULAR_PHASE_2", "TCA_GATE_PASS"],
    confidence: 96.8,
    trajectory: (t) => {
      const angle = t * Math.PI * 2;
      return {
        x: Math.cos(angle) * 55,
        y: Math.sin(angle) * 35,
        pitch: Math.sin(angle) * 15,
        yaw: Math.cos(angle) * 20,
        roll: 18 * Math.sin(angle)
      };
    }
  },
  pitch_down: {
    name: "Pitch Down (Nod Twice)",
    icon: "👇",
    speed: "Crisp",
    duration: "0.82 s",
    feeling: "Firmly nodding head downward twice",
    action: "Confirm / Select / Click OK / Accept Call",
    fsm_path: ["IDLE", "BURST_ACCEL", "NOD_STROKE_1", "NOD_STROKE_2", "TCA_GATE_PASS"],
    confidence: 98.9,
    trajectory: (t) => {
      const p = Math.sin(t * Math.PI * 4);
      return {
        x: 0,
        y: Math.max(0, p * 45),
        pitch: p * 28,
        yaw: 0,
        roll: 0
      };
    }
  },
  pitch_up: {
    name: "Pitch Up (Look Up Twice)",
    icon: "👆",
    speed: "Crisp",
    duration: "0.80 s",
    feeling: "Tilting head upward twice",
    action: "Scroll Up / Back to Home / Cancel",
    fsm_path: ["IDLE", "BURST_ACCEL", "UP_STROKE_1", "UP_STROKE_2", "TCA_GATE_PASS"],
    confidence: 98.2,
    trajectory: (t) => {
      const p = -Math.sin(t * Math.PI * 4);
      return {
        x: 0,
        y: Math.min(0, p * 45),
        pitch: p * 28,
        yaw: 0,
        roll: 0
      };
    }
  },
  right_tick: {
    name: "Right Tick (Checkmark)",
    icon: "✅",
    speed: "Compound Dynamic",
    duration: "0.95 s",
    feeling: "Dip down, sharp flick up and right",
    action: "Mark Task Done / Acknowledge Machinery Alarm",
    fsm_path: ["IDLE", "DOWN_DIP", "INFLECTION_PT", "SHARP_FLICK_RIGHT", "TCA_GATE_PASS"],
    confidence: 95.7,
    trajectory: (t) => {
      let x, y;
      if (t < 0.35) {
        const sub = t / 0.35;
        x = -15 * (1 - sub);
        y = sub * 25;
      } else {
        const sub = (t - 0.35) / 0.65;
        x = -15 + sub * 70;
        y = 25 - sub * 60;
      }
      return {
        x: x,
        y: y,
        pitch: y * 0.5,
        yaw: x * 0.6,
        roll: x * 0.2
      };
    }
  },
  yaw_left: {
    name: "Yaw Left (Turn Left Twice)",
    icon: "👈",
    speed: "Double Glance",
    duration: "0.85 s",
    feeling: "Looking over left shoulder twice",
    action: "Previous Page / Turn Wheelchair Left",
    fsm_path: ["IDLE", "BURST_YAW", "GLANCE_1", "GLANCE_2", "TCA_GATE_PASS"],
    confidence: 97.9,
    trajectory: (t) => {
      const y = -Math.sin(t * Math.PI * 4);
      return {
        x: Math.min(0, y * 50),
        y: 0,
        pitch: 0,
        yaw: y * 32,
        roll: 0
      };
    }
  },
  yaw_right: {
    name: "Yaw Right (Turn Right Twice)",
    icon: "👉",
    speed: "Double Glance",
    duration: "0.84 s",
    feeling: "Looking over right shoulder twice",
    action: "Next Page / Turn Wheelchair Right",
    fsm_path: ["IDLE", "BURST_YAW", "GLANCE_1", "GLANCE_2", "TCA_GATE_PASS"],
    confidence: 98.1,
    trajectory: (t) => {
      const y = Math.sin(t * Math.PI * 4);
      return {
        x: Math.max(0, y * 50),
        y: 0,
        pitch: 0,
        yaw: y * 32,
        roll: 0
      };
    }
  },
  z_stroke: {
    name: "Z-Gesture (Trace Z)",
    icon: "⚡",
    speed: "Complex Multi-Stroke",
    duration: "1.20 s",
    feeling: "Trace letter 'Z' with head/nose in air",
    action: "Emergency SOS / Custom Macro Trigger",
    fsm_path: ["IDLE", "TOP_BAR", "DIAGONAL_STROKE", "BOTTOM_BAR", "TCA_GATE_PASS"],
    confidence: 94.6,
    trajectory: (t) => {
      let x, y;
      if (t < 0.33) {
        const sub = t / 0.33;
        x = -40 + sub * 80;
        y = -30;
      } else if (t < 0.66) {
        const sub = (t - 0.33) / 0.33;
        x = 40 - sub * 80;
        y = -30 + sub * 60;
      } else {
        const sub = (t - 0.66) / 0.34;
        x = -40 + sub * 80;
        y = 30;
      }
      return {
        x: x,
        y: y,
        pitch: y * 0.4,
        yaw: x * 0.45,
        roll: (x + y) * 0.1
      };
    }
  },
  rest_neutral: {
    name: "Rest / Neutral State",
    icon: "💤",
    speed: "Static / Natural",
    duration: "Continuous",
    feeling: "Relaxed natural head posture",
    action: "Idle State (Prevents Accidental False Clicks)",
    fsm_path: ["IDLE", "STATIONARY", "REJECT_NOISE", "IDLE"],
    confidence: 99.8,
    trajectory: (t) => {
      // Natural slight breathing micro-tremor (< 2 deg)
      return {
        x: Math.sin(t * Math.PI * 2) * 2,
        y: Math.cos(t * Math.PI * 2) * 1.5,
        pitch: Math.sin(t * Math.PI * 2) * 0.8,
        yaw: 0,
        roll: 0
      };
    }
  }
};

// --- 2. State & Animation Variables ---
let currentGestureKey = "anti_clockwise";
let animationStartTime = performance.now();
let trailHistory = [];
const MAX_TRAIL = 45;

// DOM Elements
const canvas = document.getElementById("gestureCanvas");
const ctx = canvas ? canvas.getContext("2d") : null;
const metaGestureName = document.getElementById("metaGestureName");
const metaFeeling = document.getElementById("metaFeeling");
const metaAction = document.getElementById("metaAction");
const metaDuration = document.getElementById("metaDuration");
const fsmBadge = document.getElementById("fsmBadge");
const confVal = document.getElementById("confVal");
const confFill = document.getElementById("confFill");
const actionBanner = document.getElementById("actionBanner");

// Setup Canvas Resolution
function resizeCanvas() {
  if (!canvas) return;
  const rect = canvas.getBoundingClientRect();
  canvas.width = rect.width * window.devicePixelRatio;
  canvas.height = rect.height * window.devicePixelRatio;
  ctx.scale(window.devicePixelRatio, window.devicePixelRatio);
}
window.addEventListener("resize", resizeCanvas);

// Select Gesture Function
function selectGesture(key) {
  if (!GESTURES[key]) return;
  currentGestureKey = key;
  animationStartTime = performance.now();
  trailHistory = [];
  
  // Update Buttons
  document.querySelectorAll(".gesture-btn").forEach(btn => {
    btn.classList.toggle("active", btn.dataset.gesture === key);
  });

  // Update Meta Info
  const g = GESTURES[key];
  if (metaGestureName) metaGestureName.textContent = `${g.icon} ${g.name}`;
  if (metaFeeling) metaFeeling.textContent = g.feeling;
  if (metaAction) metaAction.textContent = g.action;
  if (metaDuration) metaDuration.textContent = g.duration;
  
  if (actionBanner) {
    actionBanner.innerHTML = `<strong>Active Mapping:</strong> ${g.action}`;
    actionBanner.style.borderColor = "var(--primary)";
    setTimeout(() => {
      actionBanner.style.borderColor = "rgba(45, 212, 191, 0.3)";
    }, 400);
  }
}

// 60 FPS Render Loop
function renderSimulator(time) {
  if (!ctx || !canvas) return;
  
  const g = GESTURES[currentGestureKey];
  const elapsed = (time - animationStartTime) / 1000;
  // Loop duration is roughly 1.5s
  const cycleTime = (elapsed % 1.6) / 1.6;
  
  // Calculate Head Kinematics
  const k = g.trajectory(cycleTime);
  
  // Update FSM state based on phase
  const path = g.fsm_path;
  const stepIdx = Math.min(path.length - 1, Math.floor(cycleTime * path.length));
  const activeFsm = path[stepIdx];
  if (fsmBadge) fsmBadge.textContent = activeFsm;
  
  // Animate Confidence Bar
  const targetConf = (cycleTime > 0.6) ? g.confidence : (20 + cycleTime * 90);
  if (confVal) confVal.textContent = `${targetConf.toFixed(1)}%`;
  if (confFill) confFill.style.width = `${Math.min(100, targetConf)}%`;
  
  // Clear Canvas
  const w = canvas.getBoundingClientRect().width;
  const h = canvas.getBoundingClientRect().height;
  ctx.clearRect(0, 0, w, h);
  
  const centerX = w / 2;
  const centerY = h / 2 - 10;
  
  // Draw Subtle Radar / Compass Grid
  ctx.save();
  ctx.strokeStyle = "rgba(255, 255, 255, 0.05)";
  ctx.lineWidth = 1;
  ctx.beginPath();
  ctx.arc(centerX, centerY, 80, 0, Math.PI * 2);
  ctx.arc(centerX, centerY, 50, 0, Math.PI * 2);
  ctx.stroke();
  
  ctx.beginPath();
  ctx.moveTo(centerX - 90, centerY);
  ctx.lineTo(centerX + 90, centerY);
  ctx.moveTo(centerX, centerY - 90);
  ctx.lineTo(centerX, centerY + 90);
  ctx.stroke();
  ctx.restore();
  
  // Add Point to Trail
  const posX = centerX + k.x;
  const posY = centerY + k.y;
  trailHistory.push({ x: posX, y: posY, alpha: 1.0 });
  if (trailHistory.length > MAX_TRAIL) {
    trailHistory.shift();
  }
  
  // Draw Kinematic Trail (Glow effect)
  ctx.save();
  ctx.lineCap = "round";
  ctx.lineJoin = "round";
  for (let i = 1; i < trailHistory.length; i++) {
    const p1 = trailHistory[i - 1];
    const p2 = trailHistory[i];
    const ratio = i / trailHistory.length;
    ctx.strokeStyle = `rgba(56, 189, 248, ${ratio * 0.75})`;
    ctx.lineWidth = 2 + ratio * 4;
    ctx.beginPath();
    ctx.moveTo(p1.x, p1.y);
    ctx.lineTo(p2.x, p2.y);
    ctx.stroke();
  }
  ctx.restore();
  
  // Draw Simulated 3D Wearable Head Avatar
  ctx.save();
  ctx.translate(posX, posY);
  
  // Apply Roll & Yaw Tilt
  const rotRad = (k.roll || 0) * Math.PI / 180;
  ctx.rotate(rotRad);
  
  // Outer Cap Silhouette
  ctx.fillStyle = "rgba(30, 41, 59, 0.9)";
  ctx.strokeStyle = (targetConf >= 65) ? "#38bdf8" : "#64748b";
  ctx.lineWidth = 2.5;
  ctx.shadowColor = (targetConf >= 65) ? "rgba(56, 189, 248, 0.6)" : "transparent";
  ctx.shadowBlur = 15;
  
  // Head Circle
  ctx.beginPath();
  ctx.arc(0, 0, 26, 0, Math.PI * 2);
  ctx.fill();
  ctx.stroke();
  
  // Cap Visor / Front Pointer
  ctx.fillStyle = "#38bdf8";
  ctx.beginPath();
  // Nose / Visor indicator points according to pitch and yaw
  const visorLen = 14 + (k.pitch || 0) * 0.3;
  ctx.moveTo(-8, -24);
  ctx.lineTo(0, -24 - visorLen);
  ctx.lineTo(8, -24);
  ctx.closePath();
  ctx.fill();
  
  // Center IMU Sensor Module Dot (ESP32-S3 + BNO085)
  ctx.fillStyle = "#2dd4bf";
  ctx.beginPath();
  ctx.arc(0, 0, 4.5, 0, Math.PI * 2);
  ctx.fill();
  
  ctx.restore();
  
  // Draw Accelerometer & Gyro Real-Time Waveforms at bottom
  ctx.save();
  const waveY = h - 26;
  ctx.strokeStyle = "rgba(45, 212, 191, 0.4)";
  ctx.lineWidth = 1.5;
  ctx.beginPath();
  for (let x = 20; x < w - 20; x += 3) {
    const wave = Math.sin((x * 0.05) + elapsed * 6) * Math.min(10, Math.abs(k.x + k.y) * 0.25);
    if (x === 20) ctx.moveTo(x, waveY + wave);
    else ctx.lineTo(x, waveY + wave);
  }
  ctx.stroke();
  
  ctx.fillStyle = "rgba(148, 163, 184, 0.6)";
  ctx.font = "10px 'JetBrains Mono', monospace";
  ctx.fillText(`IMU FUSION @ 100Hz | ROLL: ${k.roll.toFixed(1)}° | PITCH: ${k.pitch.toFixed(1)}°`, 20, h - 8);
  ctx.restore();
  
  requestAnimationFrame(renderSimulator);
}

// --- 3. Code Tabs Switching ---
const CODE_SNIPPETS = {
  ble_gui: `# Step 1: Run the 60 FPS Visualizer GUI on Your Laptop
cd "Project/XGB N!/hat_tca_gbm_deploy"
pip install bleak PyQt6 pyqtgraph numpy
python gesture_display_tca.py

# Click "Scan & Connect BLE" to connect to HAT-GESTURE-XGB.
# Streams live orientations, confidence, and FSM states at 60 FPS!`,

  firmware: `// Step 2: Flash ESP32-S3 Firmware
// 1. Open firmware in Arduino IDE:
//    Project/XGB N!/hat_tca_gbm_deploy/firmware/hat_tca_firmware/hat_tca_firmware.ino
// 2. Select Board: "ESP32S3 Dev Module"
// 3. Click Upload (➡️) via USB-C
//
// Onboard LED status:
//  🔵 Blue: Broadcasting BLE as "HAT-GESTURE-XGB"
//  🟢 Green: Connected, classifying gestures @ 100 Hz in < 5 ms!`,

  train: `# Step 3: Train TCA-GBM Model from Scratch (Optional)
cd "Project/XGB N!"
python hat-xgboost-v2-tca-gbm.py

# Trains on P1-P30 dataset, evaluates 127 multi-scale features,
# exports compiled C code (xgb_model_K59.c & xgb_model_K59.h)
# with verified parity error < 1e-4 vs Python float32!`
};

function setupCodeTabs() {
  const tabBtns = document.querySelectorAll(".code-tab-btn");
  const codeDisplay = document.getElementById("codeDisplay");
  const copyBtn = document.getElementById("copyCodeBtn");
  
  if (!codeDisplay) return;

  tabBtns.forEach(btn => {
    btn.addEventListener("click", () => {
      tabBtns.forEach(b => b.classList.remove("active"));
      btn.classList.add("active");
      const tab = btn.dataset.tab;
      codeDisplay.textContent = CODE_SNIPPETS[tab] || "";
    });
  });

  if (copyBtn) {
    copyBtn.addEventListener("click", () => {
      navigator.clipboard.writeText(codeDisplay.textContent).then(() => {
        copyBtn.textContent = "Copied! ✓";
        setTimeout(() => {
          copyBtn.textContent = "Copy Code";
        }, 2000);
      });
    });
  }
}

// --- 4. Lightbox Modal for System Diagrams ---
function setupLightbox() {
  const modal = document.getElementById("lightboxModal");
  const modalImg = document.getElementById("lightboxImg");
  const closeBtn = document.getElementById("lightboxClose");
  const triggers = document.querySelectorAll(".diagram-item");

  if (!modal || !modalImg) return;

  triggers.forEach(item => {
    item.addEventListener("click", () => {
      const src = item.dataset.img;
      if (src) {
        modalImg.src = src;
        modal.classList.add("active");
      }
    });
  });

  if (closeBtn) {
    closeBtn.addEventListener("click", () => modal.classList.remove("active"));
  }

  modal.addEventListener("click", (e) => {
    if (e.target === modal) modal.classList.remove("active");
  });

  document.addEventListener("keydown", (e) => {
    if (e.key === "Escape") modal.classList.remove("active");
  });
}

// --- 5. Copy BibTeX Citation ---
function setupBibtexCopy() {
  const bibtexBtn = document.getElementById("copyBibtexBtn");
  const bibtexCode = document.getElementById("bibtexCode");
  
  if (bibtexBtn && bibtexCode) {
    bibtexBtn.addEventListener("click", () => {
      navigator.clipboard.writeText(bibtexCode.textContent.trim()).then(() => {
        bibtexBtn.textContent = "Copied! ✓";
        setTimeout(() => {
          bibtexBtn.textContent = "Copy BibTeX";
        }, 2000);
      });
    });
  }
}

// --- 6. Initialize on DOM Load ---
document.addEventListener("DOMContentLoaded", () => {
  resizeCanvas();
  
  // Setup Gesture Buttons
  document.querySelectorAll(".gesture-btn").forEach(btn => {
    btn.addEventListener("click", () => {
      selectGesture(btn.dataset.gesture);
    });
  });
  
  selectGesture("anti_clockwise");
  setupCodeTabs();
  setupLightbox();
  setupBibtexCopy();
  
  // Start 60 FPS Render Loop
  requestAnimationFrame(renderSimulator);
});
