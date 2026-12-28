# Estudos de Arduino

Este repositório é para **aprender** Arduino. Não é um produto.

## Como o Claude deve trabalhar aqui

- Escrever tudo em **português**: explicações, documentação e comentários no código.
- **Não supor nenhum conhecimento prévio** (eletrônica, C++, terminal). Explicar cada termo novo.
- Preferir código **simples e didático** a código robusto. Evitar ponteiros, classes,
  otimizações e tratamento de erros que não sejam o assunto do exercício.
- **Comentar o código** explicando o que cada parte faz e por quê.
- Todo exercício tem um `README.md` explicando o tópico.

## Ferramentas

- Placa: **Arduino Uno**
- Simulador: **Wokwi** (extensão do VS Code e `wokwi-cli`)
- Compilador: **arduino-cli**

## Estrutura de um exercício

Cada exercício fica em `exercicios/NN-nome/`, com:

- `NN-nome.ino`: o código (o nome **precisa** ser igual ao da pasta)
- `diagram.json`: o circuito
- `wokwi.toml`: aponta para o código compilado em `build/`
- `README.md`: a explicação

## Comandos (a partir da raiz do repositório)

```
arduino-cli compile --fqbn arduino:avr:uno --output-dir exercicios/01-piscar-led/build exercicios/01-piscar-led
wokwi-cli lint exercicios/01-piscar-led
wokwi-cli --timeout 5000 --expect-text "LED desligado" exercicios/01-piscar-led
```

O último comando precisa da variável de ambiente `WOKWI_CLI_TOKEN`.
Nunca gravar esse token em arquivo do repositório.
