# Exercício 2: carrinho com garra

## Etapa 1: os motores

O carrinho tem um **motor DC** (motor comum, que gira continuamente) de cada lado.
Não há volante: para virar, um lado gira mais devagar que o outro.

O Wokwi não tem motor DC, então cada motor é representado por dois LEDs:
**verde** = girando para frente, **vermelho** = girando em ré.

| Motor | Pino frente | Pino ré |
|---|---|---|
| Esquerdo | 5 | 6 |
| Direito | 3 | 11 |

## Comandos

Com a simulação rodando, clique no Monitor Serial (abaixo do circuito), digite a letra e aperte Enter.

| Letra | Ação | Esquerdo | Direito |
|---|---|---|---|
| `W` | frente | 200 | 200 |
| `S` | ré | -200 | -200 |
| `A` | vira à esquerda | 60 | 200 |
| `D` | vira à direita | 200 | 60 |
| `X` | para | 0 | 0 |

No carrinho real, essas letras viriam do celular por um módulo Bluetooth (HM-10).

## Etapa 2: o braço

Um **servo** é um motor que vai até um ângulo pedido, de 0 a 180 graus, e fica lá.

| Servo | Pino | Aumenta o ângulo | Diminui o ângulo |
|---|---|---|---|
| Base (gira o braço) | 8 | `J` | `L` |
| Braço (sobe e desce) | 9 | `I` | `K` |
| Garra (abre e fecha) | 10 | `O` | `C` |

Na tela, os servos aparecem de cima para baixo nesta ordem: base, braço, garra.

Cada servo tem três fios: sinal (ligado ao pino), energia (5V) e GND.
Cada comando move 10 graus. Qual lado é "abrir" ou "subir" depende de como o braço for montado.

Este exercício usa a biblioteca **Servo** (código pronto). Instale uma vez, no PowerShell:

```powershell
arduino-cli lib install Servo
```

No carrinho real, ligue os servos a uma fonte de 5V separada (o Arduino não aguenta os três),
e una o GND dessa fonte ao GND do Arduino.

## Visualizador em Python

O `visualizador.py` recebe o que o Arduino simulado envia. Ele desenha o carrinho em 3D no navegador com o braço e a garra.

Instale as bibliotecas uma vez, no PowerShell:

```powershell
python -m pip install pyserial vpython "setuptools<81"
```

Para usar:

1. Compile (`Ctrl+Shift+B`, com o `.ino` aberto) e inicie a simulação.
2. No VS Code, abra um terminal (menu **Terminal > New Terminal**) e rode:
   ```powershell
   python exercicios/02-carrinho-garra/visualizador.py
   ```
3. Digite um comando no Monitor Serial do Wokwi.

Deixe a aba do simulador visível, senão a simulação pode pausar.

Na janela 3D: arraste com o botão direito do mouse para girar a câmera e use a rodinha para aproximar.

## Conceitos novos

- **PWM**: o pino liga e desliga muito rápido. Quanto mais tempo ligado, mais força.
  `analogWrite(pino, valor)` aceita de 0 a 255. Só alguns pinos do Uno fazem isso
  (os marcados com `~` na placa).
- **Função**: um bloco de instruções com nome. Criamos `mover()` e `girarMotor()`
  para não repetir código.
- **`switch`**: escolhe o que fazer conforme o valor de uma variável.

## Carrinho real

O Arduino **não tem força** para um motor: não ligue um motor direto nos pinos.
É preciso um **driver de motor** (placa que recebe o sinal do Arduino e entrega a energia
de uma bateria ao motor), como a L298N.

## Tente mudar

1. Altere `DEVAGAR` para `0` e veja como fica a curva.
2. Crie a letra `R` para girar no lugar: um lado para frente e o outro em ré.
