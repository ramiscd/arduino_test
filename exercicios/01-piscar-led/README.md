# Exercício 1: piscar um LED

O LED acende por 1 segundo, apaga por 1 segundo, e repete.

## Peças

| Peça | O que é |
|---|---|
| Arduino Uno | Um pequeno computador que executa o seu programa |
| LED | Uma luzinha. A energia só passa por ele em um sentido |
| Resistor de 220 ohms | "Freia" a corrente elétrica para o LED não queimar |

## Circuito

```
pino 8 ──► resistor ──► LED ──► GND
```

- **Pino**: um dos conectores da placa. O programa pode ligar ou desligar a energia nele.
- **GND** (terra): o caminho de volta da energia. Sem ele, o circuito fica aberto e nada acende.
- O LED tem dois lados: **A** (ânodo, o positivo, perna mais comprida) e **C** (cátodo, o negativo).

## Código

Todo programa de Arduino tem duas funções (blocos de instruções com um nome):

- `setup()`: executada uma vez, ao ligar. Serve para preparar as coisas.
- `loop()`: executada repetidamente, para sempre.

| Instrução | O que faz |
|---|---|
| `pinMode(pino, OUTPUT)` | Define o pino como saída |
| `digitalWrite(pino, HIGH)` | Liga o pino (5 volts) |
| `digitalWrite(pino, LOW)` | Desliga o pino (0 volts) |
| `delay(1000)` | Pausa por 1000 milissegundos |
| `Serial.println("texto")` | Envia uma linha de texto ao computador |

## Tente mudar

1. Faça piscar mais rápido (mude os dois `delay`). Compile de novo antes de simular.
2. Deixe o LED aceso por 2 segundos e apagado por meio segundo.
3. Troque a cor do LED no `diagram.json` para `"green"`.
