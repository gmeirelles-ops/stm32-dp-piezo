# stm32-dp-piezo

Firmware para o produto **dp-piezo** (Diponto): MCU **STM32G030F6Px** (Cortex-M0+, TSSOP-20).

Repositório criado a partir do [esp32-template](https://github.com/diponto/esp32-template.git), com GitHub Spec Kit e skills locais para Codex e Cursor.

Hardware de referência: `hw-dp-piezo/04. Projeto/ST` (KiCad).

## Estado do projeto

| Item | Valor |
|---|---|
| Target | **STM32G030F6Px** |
| SDK | STM32CubeG0 / HAL + `arm-none-eabi-gcc` (export CubeMX pendente) |
| Hardware | `hw-dp-piezo/04. Projeto/ST` |
| Constituição | v1.1.0 (driver piezo autónomo) |
| Remoto | `git@github.com:gmeirelles-ops/stm32-dp-piezo.git` |
| Firmware | Comportamento especificado; implementação pendente |

Produto **"Ligou, Tocou"**: ao energizar, o firmware executa boot seguro (GPIO em 0 V,
clock 64 MHz, TIM1 configurado mas desligado), soft-start de duty (5%→50%) e entra em
super-loop com PWM complementar TIM1 a **40 kHz** / 50% duty na ponte H **RZ7899-MS**.
Sem UART ou comunicação em v1.

> **Nota:** este MCU **não usa ESP-IDF** (template Espressif). O scaffold segue o fluxo Spec Kit do template e prepara build STM32 via export STM32CubeMX em `sdk/stm32-dp-piezo/`. Enquanto o export não existir, o CMake compila um **stub de host** (`gcc`) para validar a árvore do projeto.

## Build (stub de host)

```bash
cmake -B build -S .
cmake --build build
```

Binário de dispositivo STM32 será gerado após export CubeMX e configuração de `STM32_CUBE_PATH` (ver `sdk/stm32-dp-piezo/README.md`).

Não executar flash/erase sem autorização explícita (`AGENTS.md`).

## Próximos passos (Spec Kit)

1. ~~`/speckit.constitution`~~ — v1.1.0 ratificada (driver piezo autónomo, 40 kHz, soft-start)
2. ~~`/speckit.specify`~~ — `specs/001-piezo-autonomous-driver/spec.md`
3. ~~`/speckit.plan`~~ — `specs/001-piezo-autonomous-driver/plan.md`
4. ~~`/speckit.tasks`~~ — `specs/001-piezo-autonomous-driver/tasks.md`
5. ~~`/speckit.implement`~~ — código em `components/` e `main/` (pendente: CubeMX + validação hardware)
6. Gerar projeto STM32CubeMX → `sdk/stm32-dp-piezo/` (ver checklist no README do SDK)

## Estrutura prevista

```text
components/domain/       lógica de produto (vazio)
components/drivers/      GPIO, ADC, piezo, etc. (vazio)
components/platform/stm32g0/  init, tick, UART diag (vazio)
main/                    ponto de entrada
sdk/stm32-dp-piezo/      export STM32CubeMX + linker
specs/                   artefatos Spec Kit (por feature)
```

## Guia do template (referência)

O restante deste README documenta o fluxo genérico do [esp32-template](https://github.com/diponto/esp32-template.git). Para este repositório, substitua menções a `idf.py` e ESP-IDF por build STM32Cube (`make`/`cmake` + `arm-none-eabi-gcc`) quando aplicável.

---

# Guia do Template ESP32 (referência)

Template para criar projetos ESP32-family com ESP-IDF, opção de ESP-ADF, GitHub Spec Kit e skills locais para Codex e Cursor.

A ideia deste template é simples: você conduz o projeto pelos comandos do Spec Kit; o agente no Codex ou no Cursor executa inspeção, Git, geração de arquivos, build e validações. Você não precisa operar manualmente os scripts `.specify/`, comandos Git ou `idf.py`, salvo quando quiser conferir algo por conta própria.

## O Que Vem Pronto

- `AGENTS.md`: regras de segurança, arquitetura, diagnóstico e validação para firmware.
- `$esp-idf` e `/esp-idf`: skill local para ESP-IDF (legado do template; não aplicável ao STM32G030).
- `$speckit-*` no Codex e `/speckit-*` no Cursor: skills locais do GitHub Spec Kit.
- `.specify/`: infraestrutura Spec Kit, constituição, templates e scripts.
- `.agents/skills/`: skills para Codex.
- `.cursor/skills/` e `.cursor/rules/`: skills e regras para Cursor.
- Scripts Spec Kit para Linux/macOS/WSL/Git Bash e Windows PowerShell.
- `.gitignore` e `.gitattributes` para um template portável entre Windows, Linux e macOS.
