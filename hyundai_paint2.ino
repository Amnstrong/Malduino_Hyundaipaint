#include <Keyboard.h>
#include <Mouse.h>

// ---------- AJUSTES ----------
// El mouse se mueve 1.25x más de lo pedido (escala 125%), se compensa aquí
float ESCALA_X = 1.25;
float ESCALA_Y = 1.25;

// Centro del lienzo (maximizado)
const int CX = 960;
const int CY = 594;

// Óvalo horizontal exterior e interior (aro de Hyundai)
const int RX_EXT = 260;
const int RY_EXT = 140;
const int RX_INT = 232;
const int RY_INT = 114;

// Barra de Paint (ventana maximizada)
const int TOOL_LINEA_X  = 581, TOOL_LINEA_Y  = 104;
const int TOOL_OVALO_X  = 635, TOOL_OVALO_Y  = 104;
const int TOOL_CUBETA_X = 378, TOOL_CUBETA_Y = 111;

// Botón multicolor "Editar colores" y campos RGB calibrados
const int EDIT_COLOR_X = 1310, EDIT_COLOR_Y = 135;
const int RGB_X        = 1090;
const int RGB_ROJO_Y   = 345;
const int RGB_VERDE_Y  = 390;
const int RGB_AZUL_Y   = 435;
// -----------------------------

// Puntos de los 4 bordes curvos de la "H" (relativos al centro CX, CY)
const int curvaExtIzq[][2] = {
  {-70, -118}, {-98, -75}, {-125, -20}, {-148, 35}, {-165, 92}
};

const int curvaIntSup[][2] = {
  {-22, -120}, {-42, -80}, {-54, -42}, {-52, -22}, {-36, -15},
  {  5,  -20}, { 55, -38}, { 98, -66}, {135, -100}
};

const int curvaIntInf[][2] = {
  {-135, 100}, {-98, 66}, {-55, 38}, {-5, 20}, {36, 15},
  {  52,  22}, { 54, 42}, { 42, 80}, {22, 120}
};

const int curvaExtDer[][2] = {
  {165, -92}, {148, -35}, {125, 20}, {98, 75}, {70, 118}
};

void setup() {
  Serial.begin(9600);
  Keyboard.begin();
  Mouse.begin();
  delay(2000);
  Serial.println("Escribe 1 para dibujar.");
}

void irAEsquina() {
  for (int i = 0; i < 40; i++) {
    Mouse.move(-127, -127, 0);
    delay(5);
  }
  delay(100);
}

void moverRel(int dx, int dy) {
  int faltaX = round(dx / ESCALA_X);
  int faltaY = round(dy / ESCALA_Y);
  while (faltaX != 0 || faltaY != 0) {
    int sx = constrain(faltaX, -127, 127);
    int sy = constrain(faltaY, -127, 127);
    Mouse.move(sx, sy, 0);
    faltaX -= sx;
    faltaY -= sy;
    delay(5);
  }
}

void moverA(int x, int y) {
  irAEsquina();
  moverRel(x, y);
  delay(150);
}

void clicEn(int x, int y) {
  moverA(x, y);
  Mouse.click(MOUSE_LEFT);
  delay(300);
}

void arrastrar(int x1, int y1, int x2, int y2) {
  moverA(x1, y1);
  Mouse.press(MOUSE_LEFT);
  delay(150);
  moverRel(x2 - x1, y2 - y1);
  delay(150);
  Mouse.release(MOUSE_LEFT);
  delay(300);

  // Clic en zona vacía del lienzo para fijar y deseleccionar la figura
  clicEn(CX - 350, CY);
  delay(200);
}

void trazarCurva(const int pts[][2], int n) {
  for (int i = 0; i < n - 1; i++) {
    arrastrar(CX + pts[i][0],     CY + pts[i][1],
              CX + pts[i + 1][0], CY + pts[i + 1][1]);
  }
}

void escribirCampoRGB(int y, const char* valor) {
  clicEn(RGB_X, y);
  delay(150);
  Keyboard.press(KEY_LEFT_CTRL);
  Keyboard.press('a');
  delay(100);
  Keyboard.releaseAll();
  delay(100);
  Keyboard.write(KEY_BACKSPACE);
  delay(100);
  Keyboard.print(valor);
  delay(200);
}

void seleccionarColorRGB(const char* r, const char* g, const char* b) {
  clicEn(EDIT_COLOR_X, EDIT_COLOR_Y);
  delay(700);

  escribirCampoRGB(RGB_ROJO_Y,  r);
  escribirCampoRGB(RGB_VERDE_Y, g);
  escribirCampoRGB(RGB_AZUL_Y,  b);

  delay(250);
  Keyboard.write(KEY_RETURN);
  delay(500);
}

void abrirPaint() {
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('r');
  delay(150);
  Keyboard.releaseAll();
  delay(800);

  Keyboard.print("mspaint");
  delay(300);
  Keyboard.write(KEY_RETURN);
  delay(4000);

  Keyboard.press(KEY_LEFT_ALT);
  Keyboard.press(' ');
  delay(150);
  Keyboard.releaseAll();
  delay(500);
  Keyboard.write('x');
  delay(1000);

  Keyboard.write(KEY_ESC);
  delay(1500);
}

void dibujarHyundai() {
  // 1) Seleccionar el azul oficial #002C5F (RGB: 0, 44, 95)
  seleccionarColorRGB("0", "44", "95");

  // 2) Dibujar óvalo exterior e interior
  clicEn(TOOL_OVALO_X, TOOL_OVALO_Y);
  arrastrar(CX - RX_EXT, CY - RY_EXT, CX + RX_EXT, CY + RY_EXT);
  arrastrar(CX - RX_INT, CY - RY_INT, CX + RX_INT, CY + RY_INT);

  // 3) Trazar los 4 bordes curvos de la "H"
  clicEn(TOOL_LINEA_X, TOOL_LINEA_Y);
  trazarCurva(curvaExtIzq, sizeof(curvaExtIzq) / sizeof(curvaExtIzq[0]));
  trazarCurva(curvaIntSup, sizeof(curvaIntSup) / sizeof(curvaIntSup[0]));
  trazarCurva(curvaIntInf, sizeof(curvaIntInf) / sizeof(curvaIntInf[0]));
  trazarCurva(curvaExtDer, sizeof(curvaExtDer) / sizeof(curvaExtDer[0]));

  // 4) Rellenar con cubeta el aro y la "H" en azul
  clicEn(TOOL_CUBETA_X, TOOL_CUBETA_Y);

  // Cuerpo completo de la "H"
  clicEn(CX, CY);

  // Tramos del aro exterior
  clicEn(CX - 245, CY);       // Costado izquierdo
  clicEn(CX + 245, CY);       // Costado derecho
  clicEn(CX + 40,  CY - 126); // Parte superior
  clicEn(CX - 40,  CY + 126); // Parte inferior

  // Empalmes donde la H se une al aro
  clicEn(CX - 46,  CY - 122);
  clicEn(CX - 150, CY + 98);
  clicEn(CX + 150, CY - 98);
  clicEn(CX + 46,  CY + 122);
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == '\n' || cmd == '\r') return;

    if (cmd == '1') {
      Serial.println("Abriendo Paint...");
      abrirPaint();
      Serial.println("Dibujando...");
      dibujarHyundai();
      Serial.println("Terminado.");
    } else {
      Serial.println("Escribe 1.");
    }
  }
}