/*
 * ============================================================
 * SolarWatch — Braço Robótico Orbital (Docking & Retrieval)
 * FIAP · Global Solution 2026 · Engenharia de Software · 4º Ano
 * ============================================================
 * Descrição:
 *   Simula o braço robótico de uma estação de monitoramento
 *   solar espacial. Controla 2 servomotores via Monitor Serial
 *   e exibe status de alerta solar via LED.
 *
 * Comandos disponíveis (Monitor Serial, 9600 baud):
 *   U → Move Servo1 para CIMA   (0°  → 90°)
 *   D → Move Servo1 para BAIXO  (90° → 0°)
 *   O → Abre a garra  (Servo2: 0°  → 90°)
 *   C → Fecha a garra (Servo2: 90° → 0°)
 *   S → Exibe status atual dos servos
 *
 * Hardware:
 *   - Arduino Uno
 *   - Servo 1 (articulação do braço) → pino 9
 *   - Servo 2 (garra)                → pino 10
 *   - LED de status                  → pino 13
 *   - Fonte de bancada 5V/6V
 * ============================================================
 */

#include <Servo.h>

const int PIN_SERVO_BRACO = 9;
const int PIN_SERVO_GARRA = 10;
const int PIN_LED_STATUS  = 13;

Servo servoBraco;
Servo servoGarra;

int anguloBraco = 0;
int anguloGarra = 0;

const int ANGULO_ALTO   = 90;
const int ANGULO_BAIXO  = 0;
const int GARRA_ABERTA  = 90;
const int GARRA_FECHADA = 0;
const int DELAY_PASSO   = 15;

void moverServoSuave(Servo &servo, int &anguloAtual, int anguloAlvo);
void piscaLED(int vezes, int intervalo);
void exibirStatus();

void setup() {
  Serial.begin(9600);
  servoBraco.attach(PIN_SERVO_BRACO);
  servoGarra.attach(PIN_SERVO_GARRA);
  pinMode(PIN_LED_STATUS, OUTPUT);
  servoBraco.write(anguloBraco);
  servoGarra.write(anguloGarra);
  digitalWrite(PIN_LED_STATUS, LOW);
  piscaLED(3, 200);
  Serial.println("============================================");
  Serial.println("  SolarWatch - Braco Orbital Inicializado   ");
  Serial.println("============================================");
  Serial.println("Comandos:");
  Serial.println("  U -> Braco CIMA    D -> Braco BAIXO");
  Serial.println("  O -> Garra ABRE    C -> Garra FECHA");
  Serial.println("  S -> Status atual");
  Serial.println("--------------------------------------------");
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = toupper(Serial.read());
    switch (cmd) {
      case 'U':
        Serial.println("[U] Movendo braco para CIMA...");
        digitalWrite(PIN_LED_STATUS, HIGH);
        moverServoSuave(servoBraco, anguloBraco, ANGULO_ALTO);
        digitalWrite(PIN_LED_STATUS, LOW);
        Serial.print("    Braco em: ");
        Serial.print(anguloBraco);
        Serial.println(" graus");
        break;
      case 'D':
        Serial.println("[D] Movendo braco para BAIXO...");
        digitalWrite(PIN_LED_STATUS, HIGH);
        moverServoSuave(servoBraco, anguloBraco, ANGULO_BAIXO);
        digitalWrite(PIN_LED_STATUS, LOW);
        Serial.print("    Braco em: ");
        Serial.print(anguloBraco);
        Serial.println(" graus");
        break;
      case 'O':
        Serial.println("[O] Abrindo garra...");
        digitalWrite(PIN_LED_STATUS, HIGH);
        moverServoSuave(servoGarra, anguloGarra, GARRA_ABERTA);
        digitalWrite(PIN_LED_STATUS, LOW);
        Serial.println("    Garra ABERTA");
        break;
      case 'C':
        Serial.println("[C] Fechando garra...");
        digitalWrite(PIN_LED_STATUS, HIGH);
        moverServoSuave(servoGarra, anguloGarra, GARRA_FECHADA);
        digitalWrite(PIN_LED_STATUS, LOW);
        Serial.println("    Garra FECHADA");
        break;
      case 'S':
        exibirStatus();
        break;
      default:
        if (cmd != '\n' && cmd != '\r' && cmd != ' ') {
          Serial.print("[!] Comando desconhecido: ");
          Serial.println(cmd);
        }
        break;
    }
  }
}

void moverServoSuave(Servo &servo, int &anguloAtual, int anguloAlvo) {
  int passo = (anguloAlvo > anguloAtual) ? 1 : -1;
  while (anguloAtual != anguloAlvo) {
    anguloAtual += passo;
    servo.write(anguloAtual);
    delay(DELAY_PASSO);
  }
}

void piscaLED(int vezes, int intervalo) {
  for (int i = 0; i < vezes; i++) {
    digitalWrite(PIN_LED_STATUS, HIGH);
    delay(intervalo);
    digitalWrite(PIN_LED_STATUS, LOW);
    delay(intervalo);
  }
}

void exibirStatus() {
  Serial.println("--------------------------------------------");
  Serial.println("[S] Status do Braco Orbital:");
  Serial.print("    Servo 1 (Braco): ");
  Serial.print(anguloBraco);
  Serial.println(anguloBraco == ANGULO_ALTO ? " graus -> CIMA" : " graus -> BAIXO");
  Serial.print("    Servo 2 (Garra): ");
  Serial.print(anguloGarra);
  Serial.println(anguloGarra == GARRA_ABERTA ? " graus -> ABERTA" : " graus -> FECHADA");
  Serial.println("--------------------------------------------");
}
