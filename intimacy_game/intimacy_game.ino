/*
 * INTIMACY GAME — M5StickC PLUS2
 * An intimacy card game with questions and "detonantes" (triggers).
 *
 * Controls:
 *   Shake or Button A  → Random question card
 *   Button B            → Random detonante (trigger) card
 *   Button A (on card)  → Back to home
 *   Button B (on card)  → Back to home / new detonante
 */

#include <M5StickCPlus2.h>

// ─── Display constants (portrait: 135 wide x 240 tall) ───
static const int SCREEN_W = 135;
static const int SCREEN_H = 240;

// ─── Colors ───
#define COL_BG        TFT_BLACK
#define COL_GOLD      0xFE60   // warm gold/yellow
#define COL_WHITE     0xFFDF   // warm white
#define COL_ORANGE    0xFB40   // #FF6B00 approximation in RGB565
#define COL_HINT      0x7BEF   // grey for hints
#define COL_DARK_GRAY 0x2945

// ─── Shake detection ───
static const float SHAKE_THRESHOLD = 1.5f;  // in G
static const unsigned long SHAKE_DEBOUNCE_MS = 500;
unsigned long lastShakeTime = 0;

// ─── State machine ───
enum Screen { HOME, QUESTION, DETONANTE };
Screen currentScreen = HOME;

// ─── Questions array (~52) ───
const char* questions[] = {
  // Original 22
  "\xC2\xBFAlguna vez me has\nstalkeado?",
  "\xC2\xBFC\xC3\xB3mo se siente\nser amado?",
  "\xC2\xBFQu\xC3\xA9 h\xC3\xA1""bito te\ngustar\xC3\xADa cambiar?",
  "\xC2\xBFQu\xC3\xA9 es lo que m\xC3\xA1s\nte gusta de\nti mismo?",
  "\xC2\xBFTe da miedo\nenamorarte?",
  "\xC2\xBFCu\xC3\xA1l es tu\nmayor miedo?",
  "\xC2\xBFQu\xC3\xA9 etiquetas crees\nque tienen los dem\xC3\xA1s\nsobre ti que te\ngustar\xC3\xADa cambiar?",
  "\xC2\xBFC\xC3\xB3mo crees que es\nmi relaci\xC3\xB3n conmigo\nmismo?",
  "\xC2\xBFA la muerte de qu\xC3\xA9\nmiembro de tu familia\nes a la que m\xC3\xA1s\nle temes?",
  "\xC2\xBFAlguna vez me\nhas mentido?",
  "\xC2\xBFQu\xC3\xA9 experiencia\nnegativa de tu ni\xC3\xB1""ez\no adolescencia no has\nterminado de sanar?",
  "\xC2\xBFQu\xC3\xA9 pensaste la\nprimera vez que\nme viste?",
  "\xC2\xBFCu\xC3\xA1l fue el \xC3\xBAltimo\nmiedo que enfrentaste?",
  "\xC2\xBFHay alguna parte de\nmi cuerpo que quisieras\ntocar? \xC2\xBFCu\xC3\xA1l?",
  "\xC2\xBFTe incomoda mostrarte\nvulnerable ante m\xC3\xAD?",
  "Describe c\xC3\xB3mo se siente\nestar enamorado",
  "\xC2\xBFQu\xC3\xA9 autor te\ngustar\xC3\xADa que escribiera\nsobre ti?",
  "\xC2\xBF""Crees que eres\nexitoso?",
  "\xC2\xBF""En alg\xC3\xBAn momento has\nsentido atracci\xC3\xB3n\npor m\xC3\xAD?",
  "\xC2\xBF""C\xC3\xB3mo fue tu\nprimer beso?",
  "\xC2\xBFA qu\xC3\xA9 saben\nmis besos?",
  "\xC2\xBFQu\xC3\xA9 te ha generado\nansiedad en los\n\xC3\xBAltimos d\xC3\xADas?",
  // Additional 30
  "\xC2\xBFQu\xC3\xA9 es lo m\xC3\xA1s\nvaliente que has\nhecho por amor?",
  "\xC2\xBFCu\xC3\xA1l es tu recuerdo\nm\xC3\xA1s feliz de la\ninfancia?",
  "\xC2\xBFQu\xC3\xA9 secreto nunca\nle has contado\na nadie?",
  "\xC2\xBFQu\xC3\xA9 cambiar\xC3\xADas de\ntu pasado si\npudieras?",
  "\xC2\xBFCu\xC3\xA1ndo fue la \xC3\xBAltima\nvez que lloraste\ny por qu\xC3\xA9?",
  "\xC2\xBFQu\xC3\xA9 te hace sentir\nseguro?",
  "\xC2\xBFCu\xC3\xA1l ha sido la\nmentira m\xC3\xA1s grande\nque has dicho?",
  "\xC2\xBFQu\xC3\xA9 necesitas\nescuchar m\xC3\xA1s\nseguido?",
  "\xC2\xBFDe qu\xC3\xA9 te\narrepientes?",
  "\xC2\xBFQu\xC3\xA9 parte de ti\nmismo escondes de\nlos dem\xC3\xA1s?",
  "\xC2\xBFQu\xC3\xA9 te enamora\nde una persona?",
  "\xC2\xBFCu\xC3\xA1l es tu forma\nfavorita de recibir\namor?",
  "\xC2\xBFQu\xC3\xA9 sue\xC3\xB1o has\ndejado de perseguir?",
  "\xC2\xBFQu\xC3\xA9 persona ha\nmarcado tu vida\npara siempre?",
  "\xC2\xBFTe has sentido solo\naun estando\nacompa\xC3\xB1""ado?",
  "\xC2\xBFQu\xC3\xA9 es lo m\xC3\xA1s\ndif\xC3\xAD""cil que has tenido\nque perdonar?",
  "\xC2\xBFQu\xC3\xA9 esperas de\nesta relaci\xC3\xB3n?",
  "\xC2\xBFQu\xC3\xA9 te da verg\xC3\xBC""enza\nadmitir?",
  "\xC2\xBFCu\xC3\xA1l es la lecci\xC3\xB3n\nm\xC3\xA1s dolorosa que\nhas aprendido?",
  "\xC2\xBFQu\xC3\xA9 promesa te has\nhecho a ti mismo\nque a\xC3\xBAn no cumples?",
  "\xC2\xBFQu\xC3\xA9 te gustar\xC3\xADa\nque yo supiera\nde ti?",
  "\xC2\xBFHay algo que\nnunca me\nperdonar\xC3\xADas?",
  "\xC2\xBFQu\xC3\xA9 extra\xC3\xB1""as de\nquien eras antes?",
  "\xC2\xBF""C\xC3\xB3mo te sientes\ncuando me miras\na los ojos?",
  "\xC2\xBFQu\xC3\xA9 ser\xC3\xADa imperdonable\nen una relaci\xC3\xB3n\npara ti?",
  "\xC2\xBFAlguna vez has\nfingido ser feliz?\n\xC2\xBFPor qu\xC3\xA9?",
  "\xC2\xBFQu\xC3\xA9 conversaci\xC3\xB3n\npendiente tienes con\nalguien importante?",
  "\xC2\xBFQu\xC3\xA9 es lo m\xC3\xA1s\nbonito que alguien\nte ha dicho?",
  "\xC2\xBFQu\xC3\xA9 har\xC3\xADas si\nsupieras que no\nte van a juzgar?",
  "\xC2\xBFCu\xC3\xA1l es tu\nlenguaje del amor?"
};
const int NUM_QUESTIONS = sizeof(questions) / sizeof(questions[0]);

// ─── Detonantes array (13) ───
const char* detonantes[] = {
  "ACAR\xC3\x8D""CIAME MIENTRAS\nRESPONDES",
  "BAILA LA CANCI\xC3\x93N\nQUE EST\xC3\x81 SONANDO\nMIENTRAS RESPONDES",
  "RESPONDE\nQUIT\xC3\x81NDOTE\nUNA PRENDA",
  "SKIP\nrespond\xC3\xA9rtela\na ti mismo",
  "+3: PUEDO HACER\nTRES PREGUNTAS\nSEGUIDAS",
  "ANTI-SKIP",
  "RESPONDE SIN\nUSAR TU VOZ",
  "+2: PUEDO HACER\nDOS PREGUNTAS\nSEGUIDAS",
  "CIERRA LOS OJOS\nPARA RESPONDER",
  "DEVUELVE\nLA PREGUNTA",
  "RESPONDE EN\nTRES PALABRAS",
  "SUSURRAME LA\nRESPUESTA AL O\xC3\x8D""DO",
  "DAME UN BESO\nMIENTRAS RESPONDES"
};
const int NUM_DETONANTES = sizeof(detonantes) / sizeof(detonantes[0]);

// ─── Track last shown to avoid immediate repeats ───
int lastQuestionIdx  = -1;
int lastDetonanteIdx = -1;

// ─── Forward declarations ───
void drawHome();
void drawQuestion();
void drawDetonante();
void drawWrappedText(const char* text, int x, int y, int maxW, uint16_t color, const GFXfont* font, uint8_t textSize);
bool detectShake();
void beepShort();
int randomExcluding(int max, int exclude);

// ═══════════════════════════════════════════════════════════
void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  // Seed RNG
  randomSeed(analogRead(0) ^ micros());

  // Display setup — portrait mode
  M5.Lcd.setRotation(0);  // portrait: 135w x 240h
  M5.Lcd.fillScreen(COL_BG);
  M5.Lcd.setTextWrap(false);

  // IMU is auto-initialized by M5Unified

  drawHome();
}

// ═══════════════════════════════════════════════════════════
void loop() {
  M5.update();

  switch (currentScreen) {
    case HOME:
      if (M5.BtnA.wasPressed() || detectShake()) {
        beepShort();
        currentScreen = QUESTION;
        drawQuestion();
      }
      if (M5.BtnB.wasPressed()) {
        beepShort();
        currentScreen = DETONANTE;
        drawDetonante();
      }
      break;

    case QUESTION:
      if (M5.BtnA.wasPressed()) {
        beepShort();
        currentScreen = HOME;
        drawHome();
      }
      break;

    case DETONANTE:
      if (M5.BtnB.wasPressed()) {
        beepShort();
        currentScreen = HOME;
        drawHome();
      }
      break;
  }

  delay(20);  // ~50 Hz polling
}

// ═══════════════════════════════════════════════════════════
//  SCREENS
// ═══════════════════════════════════════════════════════════

void drawHome() {
  M5.Lcd.fillScreen(COL_BG);

  // Title: INTIMACY
  M5.Lcd.setTextColor(COL_GOLD);
  M5.Lcd.setTextDatum(TC_DATUM);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setFreeFont(&FreeSansBold18pt7b);
  M5.Lcd.drawString("INTIMACY", SCREEN_W / 2, 50);

  // Title: GAME
  M5.Lcd.drawString("GAME", SCREEN_W / 2, 90);

  // Divider line
  M5.Lcd.drawLine(20, 130, SCREEN_W - 20, 130, COL_DARK_GRAY);

  // Instructions
  M5.Lcd.setFreeFont(nullptr);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(COL_HINT);
  M5.Lcd.setTextDatum(TC_DATUM);
  M5.Lcd.drawString("Agita = pregunta", SCREEN_W / 2, 150);
  M5.Lcd.drawString("B = detonante", SCREEN_W / 2, 170);

  // Small bottom hint
  M5.Lcd.setTextColor(COL_DARK_GRAY);
  M5.Lcd.drawString("A o agita | B", SCREEN_W / 2, 220);
}

void drawQuestion() {
  M5.Lcd.fillScreen(COL_BG);

  int idx = randomExcluding(NUM_QUESTIONS, lastQuestionIdx);
  lastQuestionIdx = idx;

  // Draw question text centered with wrapping
  M5.Lcd.setTextColor(COL_WHITE);
  M5.Lcd.setFreeFont(&FreeSans9pt7b);
  M5.Lcd.setTextSize(1);

  drawWrappedText(questions[idx], 10, 30, SCREEN_W - 20, COL_WHITE, &FreeSans9pt7b, 1);

  // Bottom hint
  M5.Lcd.setFreeFont(nullptr);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(COL_HINT);
  M5.Lcd.setTextDatum(TL_DATUM);
  M5.Lcd.drawString("< volver (A)", 8, 222);
}

void drawDetonante() {
  M5.Lcd.fillScreen(COL_BG);

  int idx = randomExcluding(NUM_DETONANTES, lastDetonanteIdx);
  lastDetonanteIdx = idx;

  // Decorative top/bottom bars
  M5.Lcd.fillRect(0, 0, SCREEN_W, 4, COL_ORANGE);
  M5.Lcd.fillRect(0, SCREEN_H - 4, SCREEN_W, 4, COL_ORANGE);

  // Label
  M5.Lcd.setFreeFont(nullptr);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(COL_HINT);
  M5.Lcd.setTextDatum(TC_DATUM);
  M5.Lcd.drawString("DETONANTE", SCREEN_W / 2, 12);

  // Detonante text
  M5.Lcd.setTextColor(COL_ORANGE);
  M5.Lcd.setFreeFont(&FreeSansBold9pt7b);
  M5.Lcd.setTextSize(1);

  drawWrappedText(detonantes[idx], 10, 50, SCREEN_W - 20, COL_ORANGE, &FreeSansBold9pt7b, 1);

  // Bottom hint
  M5.Lcd.setFreeFont(nullptr);
  M5.Lcd.setTextSize(1);
  M5.Lcd.setTextColor(COL_HINT);
  M5.Lcd.setTextDatum(TL_DATUM);
  M5.Lcd.drawString("< volver (B)", 8, 222);
}

// ═══════════════════════════════════════════════════════════
//  TEXT WRAPPING
// ═══════════════════════════════════════════════════════════

void drawWrappedText(const char* text, int x, int y, int maxW, uint16_t color, const GFXfont* font, uint8_t textSize) {
  M5.Lcd.setFreeFont(font);
  M5.Lcd.setTextSize(textSize);
  M5.Lcd.setTextColor(color);
  M5.Lcd.setTextDatum(TL_DATUM);

  int lineHeight = 22;  // approximate line height for 9pt font
  int cursorY = y;

  // Split by explicit newlines first, then word-wrap each segment
  String input = String(text);
  int startPos = 0;

  while (startPos < (int)input.length()) {
    // Find next newline
    int nlPos = input.indexOf('\n', startPos);
    String segment;
    if (nlPos == -1) {
      segment = input.substring(startPos);
      startPos = input.length();
    } else {
      segment = input.substring(startPos, nlPos);
      startPos = nlPos + 1;
    }

    // Word-wrap this segment
    if (segment.length() == 0) {
      cursorY += lineHeight;
      continue;
    }

    String line = "";
    int i = 0;
    while (i < (int)segment.length()) {
      // Find next word
      int spacePos = segment.indexOf(' ', i);
      String word;
      if (spacePos == -1) {
        word = segment.substring(i);
        i = segment.length();
      } else {
        word = segment.substring(i, spacePos);
        i = spacePos + 1;
      }

      String testLine = (line.length() == 0) ? word : (line + " " + word);
      int tw = M5.Lcd.textWidth(testLine);

      if (tw > maxW && line.length() > 0) {
        // Draw current line and start new one
        M5.Lcd.drawString(line, x, cursorY);
        cursorY += lineHeight;
        line = word;
      } else {
        line = testLine;
      }
    }
    // Draw remaining text
    if (line.length() > 0) {
      M5.Lcd.drawString(line, x, cursorY);
      cursorY += lineHeight;
    }
  }
}

// ═══════════════════════════════════════════════════════════
//  SHAKE DETECTION
// ═══════════════════════════════════════════════════════════

bool detectShake() {
  unsigned long now = millis();
  if (now - lastShakeTime < SHAKE_DEBOUNCE_MS) return false;

  auto imu = M5.Imu;
  float ax, ay, az;

  auto data = M5.Imu.getImuData();
  ax = data.accel.x;
  ay = data.accel.y;
  az = data.accel.z;

  // Check if any axis exceeds threshold (values are in G)
  if (fabsf(ax) > SHAKE_THRESHOLD ||
      fabsf(ay) > SHAKE_THRESHOLD ||
      fabsf(az) > SHAKE_THRESHOLD) {
    lastShakeTime = now;
    return true;
  }
  return false;
}

// ═══════════════════════════════════════════════════════════
//  UTILITIES
// ═══════════════════════════════════════════════════════════

void beepShort() {
  M5.Speaker.tone(1800, 50);
}

int randomExcluding(int max, int exclude) {
  if (max <= 1) return 0;
  int idx;
  do {
    idx = random(0, max);
  } while (idx == exclude);
  return idx;
}
