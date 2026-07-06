# Research: Driver Piezo Autónomo ("Ligou, Tocou")

**Feature**: `specs/001-piezo-autonomous-driver/spec.md`  
**Date**: 2026-07-06

Este documento consolida decisões técnicas necessárias para implementar o driver piezo autónomo
em STM32G030F6Px, resolvendo itens ainda abertos na constituição v1.1.0 e na spec.

---

## Clock tree e frequência de TIM1

**Decision**: Usar HSI 16 MHz com PLL para gerar **SYSCLK = 64 MHz**, sem divisão em APB,
fazendo TIM1 operar a 64 MHz.

**Rationale**:

- 64 MHz é o máximo do G030 e está alinhado à constituição (Product Constraints).
- Usar o clock máximo aumenta resolução do timer para ajustar dead-time e duty.

**Alternatives considered**:

- HSI sem PLL (16 MHz) → exigiria `ARR` muito pequeno para 40 kHz, reduzindo resolução de duty.
- HSE externo (cristal) → não previsto no hardware ST atual; exigiria alteração de placa.

---

## Parâmetros TIM1 para 40 kHz e 50 % duty

**Decision**:

- `TIM1_PSC = 0`
- `TIM1_ARR = 1599`  
  f = 64 MHz / (PSC+1) / (ARR+1) = 64e6 / 1600 = **40.000 kHz**
- `TIM1_CCR1 = 800` (50 % de 1600)

**Rationale**:

- Fórmula padrão de timer em modo up-counting.
- 1600 ticks por período oferecem boa resolução para duty se futuramente for ajustado.
- CCR1 = (ARR+1) / 2 mantém 50 % duty mesmo se ARR for recalculado com mesma relação.

**Alternatives considered**:

- Usar PSC > 0 para reduzir ARR → diminuiria resolução sem benefício aparente.

---

## Dead-time (BDTR.DTG)

**Decision**: Usar dead-time nominal **300 ns**, dentro da faixa 200–500 ns da constituição.
Valor de DTG aproximado para 64 MHz é **19** ticks (15,625 ns/tick):

- 19 × 15,625 ns ≈ 297 ns

**Rationale**:

- Centro da faixa recomendada; balanceia segurança (evita shoot-through) e perdas por dead-time.
- 300 ns é valor típico para drivers de ponte H em 24 V com corrente moderada.

**Alternatives considered**:

- 200 ns: margem menor contra variações de dispositivo/temperatura.
- 500 ns: aumenta perdas de comutação e reduz tensão efetiva no piezo.

---

## Modo PWM e alinhamento

**Decision**:

- TIM1 em modo **PWM1 edge-aligned**, com saídas complementares CH1/CH1N.
- Preload habilitado em ARR/CCR para atualizações síncronas.

**Rationale**:

- PWM1 edge-aligned é o padrão para geração de onda quadrada; não há necessidade de center-aligned.
- Complementaridade nativa reduz lógica de software para manter defasagem de 180° entre saídas.

**Alternatives considered**:

- Center-aligned (modo 2 ou 3) → desnecessário para esta aplicação, sem ganho claro.

---

## Pinagem e Alternate Function

**Decision**:

- `PWM.CH1P` → **PA8** (TIM1_CH1)
- `PWM.CH1N` → **PA7** (TIM1_CH1N)
- Alternate Function TIM1 (AF2) configurado em ambos.

**Rationale**:

- Confirmado em `hw-dp-piezo/04. Projeto/ST` (KiCad) e compatível com mapeamento de pinos do STM32G030.
- Em linha com FR-008 da spec e com a constituição (Itens deferred resolvidos).

**Alternatives considered**:

- Outras combinações de pinos de TIM1 → não compatíveis com layout atual da placa ST.

---

## Estratégia de safe boot (GPIO)

**Decision**:

- Antes de associar AF TIM1, PA7/PA8 são configurados como **GPIO output LOW** com pull-down.
- Somente após clock + parâmetros TIM1 configurados é que os pinos são alternados para AF TIM1.

**Rationale**:

- Garante 0 V efetivo no piezo até que o timer esteja pronto, evitando pulsos espúrios.
- Segue explicitamente a sequência de boot seguro da constituição.

**Alternatives considered**:

- Deixar pinos em modo analog sem drive → menos controle sobre tempo de transição; optou-se por LOW explícito.

---

## Soft-start (rampa de duty)

**Decision**:

- Degraus de duty em **5 %**, **10 %**, **25 %**, **50 %** do valor nominal.
- Cada degrau dura aproximadamente **1 ms** (baseado em SysTick de 1 ms).
- Rampa total ≈ 4 ms antes de entrar em regime permanente.

**Rationale**:

- Atende SC-001 (tempo total ≤ 500 ms) com ampla margem.
- Protege contra estalos mecânicos e picos de corrente na partida.

**Alternatives considered**:

- Degraus adicionais mais granulares (ex.: 5/10/15/20/30/40/50) → complexidade maior sem benefício claro.

---

## Dependência STM32CubeMX

**Decision**:

- Gerar projeto CubeMX para STM32G030F6Px com:
  - Clock configurado para 64 MHz
  - TIM1 com CH1/CH1N e dead-time
  - GPIO PA7/PA8 em AF TIM1
- Exportar para `sdk/stm32-dp-piezo/` e integrar ao CMake raiz via `STM32_CUBE_PATH`.

**Rationale**:

- Garante inicialização de baixo nível correta (clock, interrupções, startup code).
- Permite build de dispositivo com `arm-none-eabi-gcc` seguindo a constituição (Princípio V).

**Alternatives considered**:

- Escrever startup/clock manualmente sem CubeMX → possível, porém mais sujeito a erro e menos alinhado com fluxo Diponto.

---

## UART e diagnósticos

**Decision**:

- PA9/PA10 (UART1) permanecem **não inicializados** em v1.
- Nenhum canal de diagnóstico digital é exposto pelo firmware.

**Rationale**:

- Alinhado a FR-009 e à constituição (v1 sem comms).
- Simplifica o firmware e evita decisões prematuras de protocolo.

**Alternatives considered**:

- UART opcional para debug em bancada → deixado para feature futura, para não fixar contratos prematuros.

