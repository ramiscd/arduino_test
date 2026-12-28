# Estudos de Arduino

**Arduino** é uma placa com um pequeno computador (o *microcontrolador*) que você programa
para controlar coisas: luzes, motores, sensores. Aqui usamos o modelo **Uno**, sem precisar
ter a placa: o **Wokwi** simula ela na tela.

## As ferramentas

| Ferramenta | Para que serve |
|---|---|
| VS Code | Editor onde você lê e escreve o código |
| arduino-cli | **Compila**: transforma o código no arquivo que a placa executa |
| Extensão Wokwi | Mostra o circuito e simula a placa dentro do VS Code |
| wokwi-cli | Simula pelo terminal (a janela de comandos), sem desenho na tela |

## Instalação (Windows)

No PowerShell:

```powershell
winget install --id ArduinoSA.CLI -e
arduino-cli core install arduino:avr     # suporte à placa Uno
arduino-cli lib install Servo            # biblioteca dos servos (exercício 2)
iwr https://wokwi.com/ci/install.ps1 -useb | iex
```

No VS Code, instale a extensão **Wokwi Simulator**.
Depois de instalar, feche e abra o VS Code para ele enxergar os programas novos.

## Ativar a licença do Wokwi (uma vez a cada 30 dias)

No VS Code, aperte `F1`, escolha **Wokwi: Request a new License** e siga o navegador.
Veja os termos de uso em <https://wokwi.com/license>.

## Como simular um exercício

1. Abra esta pasta no VS Code.
2. Abra o arquivo `.ino` do exercício.
3. Aperte `Ctrl+Shift+B` para compilar.
4. Aperte `F1`, escolha **Wokwi: Select Config File** e selecione o `wokwi.toml` do exercício.
5. Aperte `F1` e escolha **Wokwi: Start Simulator**.

Mudou o código? Repita o passo 3 e reinicie a simulação.

## Token do wokwi-cli (opcional)

O `wokwi-cli` pede um **token**, uma senha que identifica sua conta.

1. Crie um em <https://wokwi.com/dashboard/ci>.
2. No PowerShell, guarde-o no Windows (troque o texto entre aspas):
   ```powershell
   [Environment]::SetEnvironmentVariable('WOKWI_CLI_TOKEN', 'seu-token', 'User')
   ```
3. Feche e abra o terminal.

Não coloque o token em nenhum arquivo deste projeto. O plano gratuito tem um limite mensal
de minutos de simulação (veja <https://wokwi.com/pricing>).

Para testar:

```powershell
wokwi-cli --timeout 5000 --expect-text "LED desligado" exercicios/01-piscar-led
```

## Exercícios

1. [Piscar um LED](exercicios/01-piscar-led/README.md)
2. [Carrinho com garra](exercicios/02-carrinho-garra/README.md)
