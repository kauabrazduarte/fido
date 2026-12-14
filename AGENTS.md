# Orientações para agentes — FIDO

## Contexto do projeto

FIDO é um robô físico de companhia inspirado conceitualmente em Fido, de *86: Eighty-Six*. O objetivo é transmitir presença, individualidade, continuidade e companheirismo por meio de personalidade, memória, percepção e interação física. A referência não exige reproduzir a aparência do personagem.

## Instruções de trabalho

- O projeto está em fase inicial. O README registra contexto e possibilidades planejadas; não trate tecnologias, componentes ou arquitetura ainda não confirmados como decisões finais.
- **Não inicie implementações sem solicitação explícita.** Quando houver um pedido explícito, trabalhe no escopo solicitado e preserve a simplicidade e a clareza da arquitetura.
- Não invente pinagem, ligações elétricas ou requisitos de módulos antes de confirmar os componentes físicos adquiridos.
- Considere os limites de memória, processamento, energia e conectividade do ESP32-S3. Mantenha renderização facial e comportamentos básicos capazes de funcionar localmente, sem depender de IA.
- Preserve a separação conceitual entre Body (firmware e interação física), Brain (IA, memória e decisões) e Bridge (comunicação assíncrona). Evite acoplar o firmware a um provedor específico de IA.
- Mantenha estados operacionais independentes de estados emocionais.
- Prefira reações orientadas a eventos e regras locais a inferência contínua. Evite iniciativas repetitivas ou intrusivas.
- Trate áudio, imagens e dados de interação com privacidade. Não introduza captura, retenção ou transmissão sem que o comportamento esteja definido no escopo solicitado.
- Antes de mudanças, trace o comportamento existente e as invariantes relevantes. Siga as instruções aplicáveis do repositório e explique qualquer conflito antes de prosseguir.
- Não assuma estrutura de monorepo, bibliotecas, protocolo, provedor, política de memória ou comportamento ainda não definido. Tome decisões locais necessárias apenas quando forem compatíveis com o pedido e fáceis de revisar.
- A estrutura inicial aprovada é `apps/core` (firmware C++ com ESP-IDF) e `apps/brain` (backend Bun + TypeScript, sem interface web). Mantenha cada serviço independente; não adicione ferramentas de monorepo ou pacotes compartilhados sem necessidade concreta.
- A renderização portátil e a lógica de animação facial ficam em `apps/core/components/face`, no formato lógico de 320×240 em paisagem; `apps/test` pode fornecer adaptadores de prévia desktop sem mover ou duplicar essa lógica. A orientação física do display deve ser configurada no adaptador quando ele for integrado.
- Não adicione nem execute testes sem solicitação. Se a tarefa pedir verificação, escolha a menor prova suficiente e relate o resultado.

## Orientação de produto

FIDO deve ser curioso, amigável, leal, expressivo, observador, proativo e afetuoso, com humor ocasional. A personalidade também pode aparecer em expressões, reações, sons, iniciativas e silêncio. Evite comportamento artificialmente repetitivo.

**FIDO — More than a machine, a companion.**
