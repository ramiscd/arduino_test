# Carrinho com braço e garra em 3D, obedecendo ao Arduino simulado no Wokwi.

import serial                # pyserial: recebe o texto do Arduino
from vpython import *        # vpython: desenha objetos 3D no navegador

# ---------- Conexão com o Wokwi ----------
# "localhost" é o seu computador; 4000 é a porta definida no wokwi.toml.
ENDERECO = "rfc2217://localhost:4000"

try:
    arduino = serial.serial_for_url(ENDERECO, baudrate=9600, timeout=1)
except serial.SerialException:
    print("Não consegui conectar. A simulação do Wokwi está rodando?")
    raise SystemExit

# ---------- Cenário ----------
# Em 3D, cada posição tem três números: vector(x, y, z)
#   x = direita/esquerda, y = altura, z = frente/fundo da tela
scene.title = "Carrinho controlado pelo Arduino\n"
scene.width = 900
scene.height = 550
scene.background = color.white
scene.forward = vector(-1, -1, -1)  # direção para onde a câmera olha
scene.range = 8                     # zoom: quanto menor, mais perto

# Chão quadriculado, feito de linhas finas, para perceber o movimento.
for i in range(-60, 61, 2):
    box(pos=vector(i, 0, 0), size=vector(0.05, 0.02, 120), color=color.gray(0.7))
    box(pos=vector(0, 0, i), size=vector(120, 0.02, 0.05), color=color.gray(0.7))

# ---------- Carrinho ----------
# A frente do carrinho aponta para o lado positivo de x.
corpo = box(pos=vector(0, 1, 0), size=vector(4, 0.8, 2.4), color=color.blue)
frente = box(pos=vector(2.05, 1, 0), size=vector(0.2, 0.4, 1.6), color=color.yellow)
roda_esquerda = cylinder(pos=vector(0, 0.8, -1.7), axis=vector(0, 0, 0.5),
                         radius=0.8, color=color.black)
roda_direita = cylinder(pos=vector(0, 0.8, 1.2), axis=vector(0, 0, 0.5),
                        radius=0.8, color=color.black)

# compound junta várias peças em um objeto só, que se move por inteiro.
carrinho = compound([corpo, frente, roda_esquerda, roda_direita])

# ---------- Braço e garra ----------
# cylinder começa em "pos" e vai até "pos + axis".
# As posições são calculadas lá embaixo, a cada quadro.
COMPRIMENTO_BRACO = 2.5
COMPRIMENTO_DEDO = 0.9

torre = cylinder(radius=0.6, color=color.gray(0.4))        # base giratória
braco = cylinder(radius=0.25, color=color.orange)
punho = cylinder(radius=0.15, color=color.gray(0.3))       # onde ficam os dedos
dedo_esquerdo = cylinder(radius=0.12, color=color.red)
dedo_direito = cylinder(radius=0.12, color=color.red)

texto = wtext(text="Digite um comando no Monitor Serial do Wokwi.")

# ---------- Movimento ----------
velocidade_esquerda = 0   # valores de -255 a 255, vindos do Arduino
velocidade_direita = 0
direcao = 0               # para onde o carrinho aponta (ângulo em radianos)
angulo_base = 90          # ângulos dos servos, em graus, vindos do Arduino
angulo_braco = 90
angulo_garra = 90

QUADROS = 30              # quantas vezes o desenho é atualizado por segundo
PASSO_DE_TEMPO = 1 / QUADROS

while True:
    rate(QUADROS)  # espera o tempo certo antes do próximo quadro

    # 1) Chegou texto do Arduino? in_waiting diz quantos bytes estão esperando.
    if arduino.in_waiting > 0:
        linha = arduino.readline().decode("utf-8", errors="ignore").strip()
        partes = linha.split()
        if len(partes) == 6 and partes[0] == "DADOS":
            velocidade_esquerda = int(partes[1])   # int: texto vira número
            velocidade_direita = int(partes[2])
            angulo_base = int(partes[3])
            angulo_braco = int(partes[4])
            angulo_garra = int(partes[5])
            texto.text = (f"Motor esquerdo: {velocidade_esquerda}   "
                          f"Motor direito: {velocidade_direita}\n"
                          f"Base: {angulo_base}   Braço: {angulo_braco}   "
                          f"Garra: {angulo_garra}")

    # 2) Converte os números do Arduino em velocidade no desenho.
    esquerda = velocidade_esquerda / 50
    direita = velocidade_direita / 50

    # O carrinho avança pela média das duas rodas...
    avanco = (esquerda + direita) / 2
    # ...e gira pela diferença entre elas (2.9 é a distância entre as rodas).
    giro = (direita - esquerda) / 2.9

    # 3) Gira o carrinho em torno do eixo vertical (y).
    angulo = giro * PASSO_DE_TEMPO
    carrinho.rotate(angle=angulo, axis=vector(0, 1, 0), origin=carrinho.pos)
    direcao = direcao + angulo

    # 4) Anda um pouquinho na direção em que está apontando.
    rumo = vector(cos(direcao), 0, -sin(direcao))
    carrinho.pos = carrinho.pos + rumo * avanco * PASSO_DE_TEMPO

    scene.center = carrinho.pos  # a câmera acompanha o carrinho

    # 5) Coloca o braço em cima do carrinho.
    # radians() converte graus em radianos, a unidade usada por sin e cos.
    # Base em 90 graus = braço apontando para a frente.
    giro_base = direcao + radians(angulo_base - 90)
    # Braço em 90 graus = inclinado 45 graus para cima.
    inclinacao = radians(angulo_braco - 45)

    # Uma "direção" é uma seta de tamanho 1. Aqui, para onde o braço aponta:
    rumo_braco = vector(cos(inclinacao) * cos(giro_base),
                        sin(inclinacao),
                        -cos(inclinacao) * sin(giro_base))
    # E a direção para o lado, usada para afastar os dedos.
    lado = vector(sin(giro_base), 0, cos(giro_base))

    topo_do_carrinho = carrinho.pos + vector(0, 0.6, 0)
    torre.pos = topo_do_carrinho
    torre.axis = vector(0, 0.6, 0)

    ombro = topo_do_carrinho + vector(0, 0.6, 0)
    braco.pos = ombro
    braco.axis = rumo_braco * COMPRIMENTO_BRACO

    ponta = ombro + rumo_braco * COMPRIMENTO_BRACO

    # Garra: 0 graus = quase fechada, 180 graus = toda aberta.
    abertura = 0.3 + angulo_garra / 180 * 1.4

    punho.pos = ponta - lado * (abertura / 2)
    punho.axis = lado * abertura
    dedo_esquerdo.pos = ponta - lado * (abertura / 2)
    dedo_esquerdo.axis = rumo_braco * COMPRIMENTO_DEDO
    dedo_direito.pos = ponta + lado * (abertura / 2)
    dedo_direito.axis = rumo_braco * COMPRIMENTO_DEDO
