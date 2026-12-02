#define JOY_X 34
#define JOY_Y 35
#define JOY_SW 25

const int CENTRO = 2048;   // Valor médio do ADC de 12 bits
const int TOLERANCIA = 500;

void setup() {
  Serial.begin(115200);

  pinMode(JOY_SW, INPUT_PULLUP);

  Serial.println("Teste do Joystick ESP32");
  Serial.println("-----------------------");
}

void loop() {

  int x = analogRead(JOY_X);
  int y = analogRead(JOY_Y);

  String direcao = "CENTRO";

  if (x > CENTRO + TOLERANCIA) {
    direcao = "DIREITA";
  }
  else if (x < CENTRO - TOLERANCIA) {
    direcao = "ESQUERDA";
  }

  if (y > CENTRO + TOLERANCIA) {
    if (direcao == "CENTRO")
      direcao = "CIMA";
    else
      direcao += " + CIMA";
  }
  else if (y < CENTRO - TOLERANCIA) {
    if (direcao == "CENTRO")
      direcao = "BAIXO";
    else
      direcao += " + BAIXO";
  }

  Serial.print("X=");
  Serial.print(x);
  Serial.print("  Y=");
  Serial.print(y);
  Serial.print("  Direcao: ");
  Serial.print(direcao);

  if (digitalRead(JOY_SW) == LOW) {
    Serial.print("  BOTAO PRESSIONADO");
  }

  Serial.println();

  delay(100);
}
