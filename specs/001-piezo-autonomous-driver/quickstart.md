# Quickstart — Driver Piezo Autónomo ("Ligou, Tocou")

**Feature**: `specs/001-piezo-autonomous-driver/spec.md`  
**Plan**: `specs/001-piezo-autonomous-driver/plan.md`

Guia para validar a feature em hardware real. Não contém detalhes de implementação;
foca em passos executáveis e resultados esperados.

---

## 1. Pré-requisitos

- Toolchain `arm-none-eabi-gcc` instalada
- CMake instalado
- STM32CubeMX (ou STM32CubeIDE) com suporte ao STM32G030F6Px
- Placa dp-piezo variante ST (`hw-dp-piezo/04. Projeto/ST`)
- Transdutor piezo compatível (ressonância próxima de 40 kHz)
- ST-Link ou programador equivalente (uso requer autorização explícita conforme `AGENTS.md`)
- Osciloscópio e sonda de corrente (opcional mas recomendado)

---

## 2. Build stub (host)

Enquanto o export CubeMX não existir, apenas o stub de host é construído:

```bash
cmake -B build -S .
cmake --build build
```

Objetivo: validar árvore de diretórios e dependências de build sem gerar binário de dispositivo.

---

## 3. Gerar projeto STM32CubeMX

1. Criar novo projeto em STM32CubeMX:
   - MCU: **STM32G030F6Px**
   - Package: TSSOP20
2. Configurar clock:
   - HSI 16 MHz habilitado
   - PLL configurado para SYSCLK = **64 MHz**
3. Configurar TIM1:
   - CH1 e CH1N habilitados
   - Modo PWM1 edge-aligned
   - ARR/PSC configurados para 40 kHz (ARR ≈ 1599, PSC = 0)
   - Dead-time ≈ 300 ns em BDTR
4. Configurar GPIO:
   - PA8 → TIM1_CH1
   - PA7 → TIM1_CH1N
5. Gerar código:
   - Exportar projeto para um diretório e copiar conteúdo para `sdk/stm32-dp-piezo/`
   - Atualizar `CMakeLists.txt` raiz conforme instruções em `sdk/stm32-dp-piezo/README.md`

---

## 4. Build de dispositivo (após CubeMX)

> Este passo depende da integração de `sdk/stm32-dp-piezo/` no CMake raiz.

Exemplo (ajustar caminhos conforme integração real):

```bash
set STM32_CUBE_PATH=C:\caminho\para\stm32cube\export
cmake -B build-stm -S .
cmake --build build-stm
```

Confirmar que o binário para STM32G030F6Px é gerado sem erros.

---

## 5. Validação em hardware (SC-001 – SC-004)

### 5.1. Preparação

1. Conectar ST-Link à placa dp-piezo.
2. Programar o binário no MCU (somente com autorização explícita).
3. Conectar alimentação de +24 V conforme esquemático ST.

### 5.2. Medições recomendadas

1. **Frequência e forma de onda (SC-001, SC-003)**:
   - Medir sinais em PA8/PA7 (ou nos pontos de teste equivalentes).
   - Verificar:
     - Frequência ≈ **40 kHz**
     - Sinais complementares CH1/CH1N
     - Duty ≈ 50 % em regime
2. **Partida (SC-002)**:
   - Executar ao menos **10 ciclos** de ligar/desligar alimentação.
   - Observar:
     - Ausência de estalo mecânico audível atribuído ao transdutor.
     - Corrente de partida dentro dos limites previstos (sem picos anormais).
3. **Vibração/atomização (SC-001, SC-003)**:
   - Verificar se, em até **500 ms** após a alimentação atingir o mínimo operacional,
     há vibração/atomização suficiente para ser classificada como \"passa\" no critério
     de fabricação.
4. **Transdutor incompatível (SC-004)**:
   - Se disponível, testar um transdutor com ressonância claramente diferente de 40 kHz.
   - Confirmar que a vibração é insuficiente e que o critério de aceite o rejeita.

### 5.3. Tabela de aceite de fabricação

| Critério | Medição | Passa | Falha |
|----------|---------|-------|-------|
| SC-001 | Tempo até vibração útil após +24 V | ≤ 500 ms | > 500 ms ou sem vibração |
| SC-002 | 10 ciclos ligar/desligar | 0 estalos audíveis | Estalo em qualquer ciclo |
| SC-003 | Amplitude em regime (+24 V) | Inspeção "passa" | Vibração fraca/ausente |
| SC-004 | Transdutor fora de 40 kHz | Rejeição detectável | Passa com transdutor errado |

---

## 6. Política de flash e segurança

- Nunca executar operações de flash/erase sem seguir as regras de `AGENTS.md`.
- Registrar na documentação de validação:
  - Binário utilizado (hash/versão)
  - Revisão de hardware
  - Resultados de SC-001–SC-004

