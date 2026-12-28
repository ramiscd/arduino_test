// Exercício 2: carrinho com garra
// Etapa 2: dois motores (simulados com LEDs) e três servos no braço

#include <Servo.h>  // biblioteca (código pronto) para controlar servos

// Cada motor usa dois pinos: um para girar para frente e outro para ré.
const int ESQUERDO_FRENTE = 5;
const int ESQUERDO_RE = 6;
const int DIREITO_FRENTE = 3;
const int DIREITO_RE = 11;

// Velocidades: vão de 0 (parado) até 255 (máximo).
const int RAPIDO = 200;
const int DEVAGAR = 60;

// Pinos dos três servos do braço.
const int PINO_BASE = 8;
const int PINO_BRACO = 9;
const int PINO_GARRA = 10;

// Quantos graus o servo anda a cada comando.
const int PASSO = 10;

// Um objeto "Servo" para cada motor do braço.
Servo servoBase;
Servo servoBraco;
Servo servoGarra;

// Ângulo atual de cada servo. Todos começam no meio (90 graus).
int anguloBase = 90;
int anguloBraco = 90;
int anguloGarra = 90;

// Velocidade atual de cada motor (para enviar ao visualizador 3D).
int velocidadeEsquerda = 0;
int velocidadeDireita = 0;

// setup() roda uma vez, quando a placa liga.
void setup() {
  // Os quatro pinos dos motores são saídas.
  pinMode(ESQUERDO_FRENTE, OUTPUT);
  pinMode(ESQUERDO_RE, OUTPUT);
  pinMode(DIREITO_FRENTE, OUTPUT);
  pinMode(DIREITO_RE, OUTPUT);

  // Diz em qual pino cada servo está ligado.
  servoBase.attach(PINO_BASE);
  servoBraco.attach(PINO_BRACO);
  servoGarra.attach(PINO_GARRA);

  // Leva os servos para a posição inicial.
  servoBase.write(anguloBase);
  servoBraco.write(anguloBraco);
  servoGarra.write(anguloGarra);

  Serial.begin(9600);  // liga a comunicação com o Monitor Serial
  Serial.println("Comandos: W frente, S re, A esquerda, D direita, X parar");
  Serial.println("Braco: J/L base, I/K sobe/desce, O/C abre/fecha garra");
}

// loop() roda repetidamente.
void loop() {
  // Só faz alguma coisa se chegou uma letra pelo Monitor Serial.
  if (Serial.available() > 0) {
    char comando = Serial.read();  // lê uma letra

    // switch escolhe o que fazer de acordo com a letra.
    // Cada "case" é uma opção, e "break" encerra a opção.
    switch (comando) {
      case 'w':
      case 'W':
        mover(RAPIDO, RAPIDO);    // os dois iguais: anda reto
        break;
      case 's':
      case 'S':
        mover(-RAPIDO, -RAPIDO);  // número negativo significa ré
        break;
      case 'a':
      case 'A':
        mover(DEVAGAR, RAPIDO);   // esquerdo mais lento: vira à esquerda
        break;
      case 'd':
      case 'D':
        mover(RAPIDO, DEVAGAR);   // direito mais lento: vira à direita
        break;
      case 'x':
      case 'X':
        mover(0, 0);              // para
        break;

      // Braço: soma ou subtrai graus do ângulo atual.
      case 'j':
      case 'J':
        anguloBase = moverServo(servoBase, anguloBase + PASSO);
        break;
      case 'l':
      case 'L':
        anguloBase = moverServo(servoBase, anguloBase - PASSO);
        break;
      case 'i':
      case 'I':
        anguloBraco = moverServo(servoBraco, anguloBraco + PASSO);
        break;
      case 'k':
      case 'K':
        anguloBraco = moverServo(servoBraco, anguloBraco - PASSO);
        break;
      case 'o':
      case 'O':
        anguloGarra = moverServo(servoGarra, anguloGarra + PASSO);
        break;
      case 'c':
      case 'C':
        anguloGarra = moverServo(servoGarra, anguloGarra - PASSO);
        break;
    }

    enviarDados();  // conta ao visualizador como o carrinho está agora
  }
}

// Define a velocidade dos dois motores (de -255 a 255).
void mover(int esquerdo, int direito) {
  velocidadeEsquerda = esquerdo;  // guarda os valores
  velocidadeDireita = direito;

  girarMotor(ESQUERDO_FRENTE, ESQUERDO_RE, esquerdo);
  girarMotor(DIREITO_FRENTE, DIREITO_RE, direito);

  // Mostra as velocidades no Monitor Serial.
  Serial.print("esquerdo: ");
  Serial.print(esquerdo);
  Serial.print("   direito: ");
  Serial.println(direito);
}

// Controla UM motor.
void girarMotor(int pinoFrente, int pinoRe, int velocidade) {
  // analogWrite usa PWM: liga e desliga o pino muito rápido.
  if (velocidade >= 0) {
    analogWrite(pinoFrente, velocidade);
    analogWrite(pinoRe, 0);
  } else {
    analogWrite(pinoFrente, 0);
    analogWrite(pinoRe, -velocidade);  // o sinal de menos deixa o número positivo
  }
}

// Move UM servo e devolve o ângulo em que ele ficou.
// O "&" faz a função usar o próprio servo, e não uma cópia dele.
int moverServo(Servo &servo, int angulo) {
  // constrain mantém o número entre 0 e 180, o limite do servo.
  angulo = constrain(angulo, 0, 180);
  servo.write(angulo);

  Serial.print("angulo: ");
  Serial.println(angulo);
  return angulo;
}

// Envia uma linha que o programa em Python entende:
// DADOS esquerdo direito base braco garra
void enviarDados() {
  Serial.print("DADOS ");
  Serial.print(velocidadeEsquerda);
  Serial.print(" ");
  Serial.print(velocidadeDireita);
  Serial.print(" ");
  Serial.print(anguloBase);
  Serial.print(" ");
  Serial.print(anguloBraco);
  Serial.print(" ");
  Serial.println(anguloGarra);  // println termina a linha
}
