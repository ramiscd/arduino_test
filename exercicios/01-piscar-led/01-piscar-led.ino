// Exercício 1: piscar um LED

// Número do pino da placa onde o LED está ligado.
// "const int" significa: um número inteiro que não muda.
const int PINO_LED = 8;

// setup() roda UMA vez, quando a placa liga.
void setup() {
  // Avisa que o pino do LED é uma SAÍDA (a placa vai mandar energia por ele).
  pinMode(PINO_LED, OUTPUT);

  // Liga a comunicação com o computador, a 9600 bits por segundo.
  Serial.begin(9600);
}

// loop() roda sem parar, repetidamente, depois do setup().
void loop() {
  digitalWrite(PINO_LED, HIGH);   // HIGH = liga a energia do pino: LED acende
  Serial.println("LED ligado");   // escreve uma linha no Monitor Serial
  delay(1000);                    // espera 1000 milissegundos (1 segundo)

  digitalWrite(PINO_LED, LOW);    // LOW = desliga a energia do pino: LED apaga
  Serial.println("LED desligado");
  delay(1000);
}
