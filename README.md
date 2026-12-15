# FIDO — Autonomous AI Companion

> **More than a machine, a companion.**

FIDO é um projeto de robô físico de companhia inspirado conceitualmente em Fido, de *86: Eighty-Six*. A proposta é combinar presença física, personalidade, percepção do ambiente e continuidade entre interações para criar um companheiro expressivo — não apenas um assistente de voz.

Este repositório está no início. Este documento registra a visão e o planejamento atuais; decisões de implementação serão definidas progressivamente conforme o projeto e os componentes físicos forem confirmados.

## Visão

FIDO deverá ser curioso, amigável, leal, observador, expressivo e afetuoso, com humor ocasional. Sua presença deve aparecer na fala, nas expressões, nas reações, nos sons, nas iniciativas e também em momentos de silêncio. Memória e contexto poderão tornar a interação mais familiar ao longo do tempo, sem comportamentos repetitivos ou intrusivos.

O personagem original é uma referência conceitual e comportamental. A aparência física de FIDO poderá ser própria.

## Arquitetura conceitual

O sistema está organizado em três responsabilidades, ainda sem decisões definitivas sobre a estrutura do monorepo:

- **Body:** firmware no ESP32 para sensores, display e expressões, áudio, câmera, conectividade e comportamentos locais.
- **Brain:** processamento externo para conversação, personalidade, memória, interpretação do ambiente, decisões e planejamento.
- **Bridge:** comunicação assíncrona entre corpo e cérebro, com eventos tipados, reconexão e transmissão de mídia conforme necessário.

Os recursos de IA devem ser desacoplados do firmware e de provedores específicos. As capacidades previstas incluem LLM, STT, TTS, visão, memória e comportamento autônomo.

## Hardware planejado

| Componente | Modelo previsto | Finalidade |
|---|---|---|
| Placa principal | ESP32-S3 N16R8 | Controle físico, conectividade e processamento local |
| Display | TFT ILI9341, 2,4", 240×320 | Renderização facial |
| Touchscreen | A confirmar | Interação pelo display |
| Câmera | OV2640, 2 MP | Percepção visual |
| Microfone | INMP441 I2S | Captura de voz |
| Amplificador | MAX98357A I2S | Reprodução de áudio |
| Alto-falante | 4 Ω, 3 W | Voz e efeitos sonoros |
| Sensor de presença | LD2410C | Detecção de presença humana |
| Sensores de toque | TTP223 | Interação física |
| Alimentação inicial | USB 5 V, 2 A | Funcionamento contínuo |
| Bateria | A definir | Autonomia futura |

Os modelos são um plano inicial. Confirmar os componentes adquiridos antes de definir pinagem, conexões e requisitos elétricos.

## Tecnologias consideradas

- **Firmware:** C/C++, ESP-IDF e FreeRTOS; SPI, I2S, UART e GPIO conforme os módulos confirmados.
- **Backend:** TypeScript, Node.js ou Bun, WebSocket e SQLite inicialmente.
- **Organização:** monorepo, cuja estrutura será definida em conjunto durante o desenvolvimento.

Essas escolhas são referências atuais, não uma especificação fechada.

## Expressões e estados

O rosto deverá ser renderizado localmente no ESP32, com formas geométricas e animações procedurais, sem depender de chamadas de IA. Expressões iniciais planejadas: neutro, feliz, triste, curioso, surpreso, confuso, sonolento, pensativo, irritado e animado. Piscadas, movimento dos olhos e transições suaves podem dar naturalidade. O touchscreen deverá permitir interações com o rosto.

Estados operacionais previstos: `IDLE`, `SLEEPING`, `LISTENING`, `THINKING`, `SPEAKING`, `OBSERVING`, `INTERACTING`, `OFFLINE` e `ERROR`. Estado operacional e estado emocional são dimensões independentes.

## Comportamento e privacidade

FIDO poderá reagir a presença e toque, cumprimentar pessoas conhecidas, observar estímulos, iniciar conversas com moderação, repousar quando o ambiente estiver tranquilo e usar interações anteriores para adaptar sua familiaridade. Eventos, temporizadores e regras locais devem evitar inferências contínuas e reduzir latência e custo.

Captura de áudio e imagens e qualquer processamento associado devem respeitar a privacidade das pessoas presentes. Os detalhes de consentimento, retenção e processamento serão definidos antes de implementar esses fluxos.

## Estrutura do repositório

```text
apps/
├── core/       # Firmware C++ com ESP-IDF para o ESP32-S3
└── brain/      # Serviço Bun + TypeScript, executado localmente ou em servidor
```

O serviço `brain` é um backend sem interface web. O protocolo de comunicação entre os serviços será definido quando iniciarmos essa integração.

O núcleo visual da face fica em `apps/core/components/face` e renderiza quadros ARGB8888 de 320×240 em paisagem, sem depender de SDL ou do hardware do display. O rosto usa formas geométricas desenhadas no core, com controles independentes para os olhos e a boca na prévia. O display ILI9341 planejado tem resolução física de 240×320; a orientação paisagem será aplicada pelo adaptador do display. `apps/test` é uma prévia desktop que compõe esse mesmo núcleo em uma janela.

### Prévia da face no computador

Com CMake, um compilador C++17 e SDL2 instalados:

```sh
cmake -S apps/test -B build/face-preview
cmake --build build/face-preview
./build/face-preview/fido-face-preview
```

Pressione `Esc` ou feche a janela para sair.

## Desenvolvimento

O firmware usa ESP-IDF e C++; o serviço `brain` usa Bun e TypeScript. As decisões específicas de implementação serão tomadas conforme o projeto evoluir. Consulte [AGENTS.md](AGENTS.md) para as orientações de trabalho atuais deste repositório.
