# Futebol Substituição - ESP32 Display Controller

Sistema de display eletrónico para gestão de substituições em jogos de futebol, baseado em ESP32 com display LED matriz.

## Funcionalidades
- Display de números de jogadores (entrada/saída)
- Controlo via botões físicos ou interface web
- Comunicação WiFi/BLE para sincronização
- Alimentação por bateria ou USB

## Hardware
- ESP32 DevKit V1
- Display LED Matrix 32x16 (ou similar)
- Botões táteis
- Bateria LiPo + carregador TP4056

## Estrutura do Projeto
```
firmware/          # Código ESP32 (PlatformIO/Arduino)
web/               # Interface web opcional
docs/              # Documentação
hardware/          # Esquemáticos, PCBs (KiCad)
```

## Como Compilar
```bash
cd firmware
pio run -t upload
```