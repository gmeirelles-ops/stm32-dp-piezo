# Feature Specification: Driver Piezo Autónomo ("Ligou, Tocou")

**Feature Branch**: `001-piezo-autonomous-driver`

**Created**: 2026-07-06

**Status**: Draft

**Input**: User description: "Firmware autónomo para dp-piezo — ao energizar, inicia oscilação do transdutor piezoelétrico sem interface de comunicação. Hardware de referência em `hw-dp-piezo/04. Projeto/ST` (pinagem PWM.CH1P/CH1N). Comportamento ratificado na constituição v1.1.0."

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Operação imediata ao energizar (Priority: P1)

Um operador conecta a alimentação nominal do dispositivo dp-piezo. O transdutor piezoelétrico
deve entrar em operação de forma autónoma, sem botões, configuração ou comunicação externa,
produzindo vibração/atomização útil para a aplicação do produto.

**Why this priority**: É o valor central do produto — "ligou, tocou". Sem esta capacidade,
o dispositivo não cumpre sua função.

**Independent Test**: Aplicar alimentação nominal em bancada com transdutor piezo instalado;
verificar vibração ou atomização perceptível dentro do tempo de arranque definido nos critérios
de sucesso.

**Acceptance Scenarios**:

1. **Given** placa dp-piezo com transdutor compatível e alimentação desligada, **When** a
   alimentação nominal é aplicada, **Then** o piezo entra em oscilação contínua sem intervenção
   do operador.
2. **Given** dispositivo em operação contínua, **When** a alimentação permanece estável,
   **Then** a oscilação se mantém de forma estável sem necessidade de reinício ou ajuste.
3. **Given** dispositivo em operação, **When** observado em condições normais de bancada,
   **Then** a amplitude de vibração é suficiente para a função prevista do produto (não
   "quase inaudível" por desalinhamento de frequência).

---

### User Story 2 - Partida segura sem dano (Priority: P2)

Um técnico de fabricação ou qualidade energiza unidades em linha de produção. A partida
não deve produzir estalo mecânico audível, pico de corrente excessivo ou estresse inicial
que reduza vida útil do cristal piezo ou da ponte de potência.

**Why this priority**: Protege o hardware em campo e reduz retrabalho/rejeição na produção.
Falhas de partida são difíceis de diagnosticar sem interface de comunicação.

**Independent Test**: Monitorar forma de onda de corrente e observação auditiva/mecânica nos
primeiros milissegundos após energização; comparar com limiar de aceite da produção.

**Acceptance Scenarios**:

1. **Given** alimentação desligada e saídas do estágio de potência em repouso, **When** a
   alimentação é aplicada, **Then** não ocorre estalo mecânico audível atribuível ao transdutor
   na partida.
2. **Given** partida com rampa de potência gradual, **When** a oscilação atinge regime,
   **Then** o pico de corrente na partida permanece dentro do limite aceito pelo projeto de
   hardware (sem disparo de proteção ou aquecimento anormal imediato).
3. **Given** sequência de energização repetida (ciclos de ligar/desligar), **When** executados
   N ciclos conforme plano de teste de produção, **Then** o comportamento de partida permanece
   consistente sem degradação observável.

---

### User Story 3 - Validação de fabricação sem interface (Priority: P3)

Um inspetor de qualidade valida unidades montadas sem depender de UART, aplicativo ou
ferramenta de configuração. A aceitação baseia-se em observação física e medições elétricas
simples.

**Why this priority**: v1 não possui canal de diagnóstico digital; a produção precisa de
critérios objetivos e repetíveis.

**Independent Test**: Executar checklist de aceite de fabricação apenas com multímetro,
osciloscópio (opcional) e inspeção física — sem firmware de configuração.

**Acceptance Scenarios**:

1. **Given** unidade com transdutor correto para a revisão de firmware, **When** submetida ao
   teste de aceite, **Then** passa nos critérios de vibração, partida silenciosa e consumo em
   regime documentados no plano de validação.
2. **Given** unidade com transdutor de modelo diferente do previsto na constante de ressonância,
   **When** energizada, **Then** falha de forma detectável (vibração fraca ou ausente) no teste
   de aceite — sinalizando incompatibilidade hardware/firmware.

---

### Edge Cases

- Alimentação aplicada com rampa lenta (soft-start da fonte): o dispositivo deve iniciar
  oscilação assim que a tensão atingir o mínimo operacional, sem estado indefinido.
- Ciclo rápido ligar/desligar (hot-plug ou chaveamento): partida segura deve repetir sem
  comportamento errático acumulado.
- Transdutor ausente ou com falta de solda: o dispositivo não deve danificar a ponte de
  potência de forma catastrófica na partida (comportamento limitado por projeto de hardware
  e rampa de potência).
- Temperatura ambiente dentro da faixa operacional do produto: oscilação deve permanecer
  estável sem ajuste em runtime (frequência fixa em firmware).
- Alimentação abaixo do mínimo nominal: comportamento documentado no plano (sem oscilação
  útil ou partida incompleta — não deve danificar o estágio de saída).

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: O dispositivo MUST iniciar oscilação do transdutor piezoelétrico automaticamente
  após aplicação de alimentação nominal, sem ação do operador.
- **FR-002**: O dispositivo MUST operar de forma contínua em regime permanente após a partida,
  sem necessidade de comunicação externa em v1.
- **FR-003**: A partida MUST seguir sequência segura: saídas de potência em repouso antes da
  excitação, configuração de parâmetros de oscilação, rampa gradual de potência e só então
  regime nominal.
- **FR-004**: A rampa de partida (soft-start) MUST elevar a potência de excitação em degraus
  progressivos (ex.: 5% → 10% → 25% → 50% da potência nominal) antes de atingir regime pleno.
- **FR-005**: A frequência de excitação em regime MUST ser **40 kHz**, alinhada à ressonância
  do transdutor previsto para esta revisão de produto.
- **FR-006**: Em regime permanente, a excitação MUST operar em ciclo de trabalho de **50%**
  para maximizar amplitude diferencial no transdutor.
- **FR-007**: O estágio de potência (ponte H **RZ7899-MS**) MUST receber sinais complementares
  com tempo morto entre comutações para evitar condução simultânea dos dois lados da ponte.
- **FR-008**: O mapeamento de sinais de excitação MUST respeitar o hardware ST:
  `PWM.CH1P` → **PA8**, `PWM.CH1N` → **PA7** (`hw-dp-piezo/04. Projeto/ST`).
- **FR-009**: O dispositivo MUST NOT exigir UART, aplicativo ou protocolo de configuração em v1.
- **FR-010**: A partida MUST NOT produzir estalo mecânico audível atribuível ao transdutor
  em condições normais de aceite de fabricação.
- **FR-011**: Alterações de frequência, pinagem ou sequência de partida MUST passar pelo fluxo
  Spec Kit (spec/plan/tasks) antes de implementação, conforme constituição v1.1.0.

### Key Entities

- **Transdutor piezoelétrico**: elemento mecânico acoplado à placa; ressonância física deve
  coincidir com a frequência de excitação do firmware (40 kHz nesta revisão).
- **Unidade dp-piezo**: placa completa com MCU, ponte H, transdutor e conectores; identificada
  por revisão de hardware (`hw-dp-piezo`, variante ST) e revisão de firmware.
- **Regime de operação**: estado estável pós soft-start com oscilação contínua a 40 kHz e
  potência plena (50% ciclo de trabalho).

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: Em 100% das unidades de teste de aceite com transdutor correto, a oscilação
  útil é observável em até **500 ms** após a alimentação atingir o mínimo operacional nominal.
- **SC-002**: Em teste de partida padronizado (mínimo **10 ciclos** ligar/desligar por unidade),
  **0%** das unidades apresentam estalo mecânico audível atribuível ao transdutor.
- **SC-003**: Em regime permanente com alimentação nominal (**+24 V** conforme hardware ST),
  **100%** das unidades de aceite atingem amplitude de vibração/atomização classificada como
  "passa" no critério de inspeção de fabricação (definido no plano de validação).
- **SC-004**: Unidades com transdutor incompatível (ressonância fora da faixa de 40 kHz)
  são rejeitadas no teste de aceite com vibração insuficiente — detectabilidade **100%** no
  conjunto de amostras de validação planejado.

## Assumptions

- Hardware de referência: `hw-dp-piezo/04. Projeto/ST` (MCU **STM32G030F6Px**, revisão **v0.0.1**).
- Alimentação nominal do estágio de potência: **+24 V** (conforme esquemático ST).
- Transdutor piezo soldado na placa tem ressonância em **40 kHz** (compatível com firmware desta feature).
- Tempo morto da ponte H: valor dentro de **200–500 ns**; valor nominal de projeto **300 ns**
  até ratificação no plano de implementação.
- Duração de cada degrau do soft-start: frações de milissegundo; valor exato definido no plano
  (default de engenharia: **~1 ms** por degrau até ratificação).
- UART presente no hardware (PA9/PA10 no esquemático) fica **desabilitado e fora de escopo** em v1.
- Validação em hardware real é obrigatória antes de considerar a feature concluída; build de
  host/stub não substitui teste físico.
- Comportamento detalhado de boot, timer e soft-start está ratificado na constituição **v1.1.0**
  e será detalhado tecnicamente em `/speckit.plan` sem alterar estes requisitos de produto.
