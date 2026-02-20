# MulticronometroUsb — STM32CubeIDE Build Guide

Firmware para **STM32F401CCUx** migrado do Keil/MDK-ARM para o
**STM32CubeIDE** (arm-none-eabi-gcc).

## Pré-requisitos

| Ferramenta | Versão testada |
|---|---|
| STM32CubeIDE | ≥ 1.12 |
| arm-none-eabi-gcc (embutido no CubeIDE) | ≥ 10.x |
| STM32CubeProgrammer (para flash) | ≥ 2.x |

---

## Abrir e compilar no STM32CubeIDE

1. **Clone** (ou baixe) este repositório.

2. No STM32CubeIDE, vá em  
   **File → Import → General → Existing Projects into Workspace**,  
   selecione a pasta raiz do repositório e clique em **Finish**.

3. Confirme que o projeto se chama `MulticronometroUsb` na *Project Explorer*.

4. Pressione **Ctrl+B** (ou **Project → Build Project**) para compilar  
   a configuração **Debug**.  
   O binário gerado estará em `Debug/MulticronometroUsb.elf` (e `.hex`).

5. Para compilar a configuração **Release**, selecione-a no menu  
   *Build Configuration* e repita o passo 4.

### Gravar na placa (Flash)

Conecte a placa via ST-Link e use  
**Run → Debug** (ou **Run → Run**) no CubeIDE, que invoca  
automaticamente o STM32CubeProgrammer.

Alternativamente, grave o arquivo `.hex` com:

```bash
STM32_Programmer_CLI -c port=SWD -w Debug/MulticronometroUsb.hex -v -rst
```

---

## Build via linha de comando (sem IDE)

Certifique-se de que `arm-none-eabi-gcc` está no `PATH` e execute:

```bash
make -j$(nproc)
```

Isso gera `build/MulticronometroUsb.elf`, `.hex` e `.bin`.

Para limpar os artefatos:

```bash
make clean
```

---

## Estrutura do projeto

```
MulticronometroUsb/
├── Core/
│   ├── Inc/          — cabeçalhos HAL/usuário (main.h, stm32f4xx_it.h …)
│   ├── Src/          — main.c, stm32f4xx_it.c, stm32f4xx_hal_msp.c …
│   └── Startup/
│       └── startup_stm32f401xc.s   ← startup GCC (novo)
├── Drivers/
│   ├── CMSIS/        — CMSIS Core + Device headers
│   └── STM32F4xx_HAL_Driver/
├── FATFS/            — integração FatFs ↔ USB Host
├── Middlewares/
│   ├── ST/STM32_USB_Host_Library/
│   └── Third_Party/FatFs/
├── Source/
│   ├── Hds/          — drivers de hardware (display, teclado, DMA …)
│   ├── Includes/     — cabeçalhos de aplicação
│   └── Mdl/          — lógica de modelos (ensaio, calibração …)
├── USB_HOST/         — configuração USB Host
├── MulticronometroUsb.ioc     — CubeMX project (STM32CubeIDE)
├── STM32F401CCUx_FLASH.ld     — linker script GCC (novo)
├── Makefile                   — build via linha de comando (novo)
├── .project                   — Eclipse/CubeIDE project
└── .cproject                  — Eclipse/CubeIDE CDT managed-build config
```

---

## Notas e limitações

### Migração de retargeting (Retarget.c)

O arquivo `Source/Hds/Retarget.c` foi reescrito para remover
dependências exclusivas do Keil (`<rt_misc.h>`, `#pragma import`).
A saída UART continua funcionando via a syscall `_write` do newlib,
que redireciona `printf` para **USART1 (PB6, half-duplex, 57600 baud)**.

### Camada de compatibilidade Keil → GCC

Os seguintes arquivos foram criados ou ajustados para resolver diferenças
entre o ambiente Keil/MDK e o GCC:

| Arquivo | Propósito |
|---|---|
| `Source/AppMessages.cpp` | Define variáveis globais (`IDIOMA`, `flagEstado`, `portab` …) e stubs de funções que originalmente estavam em `Source/cidepe/` (MdlMSG.cpp, Modo0.c) |
| `Source/Includes/stm32f4_periph_compat.h` | Mapeia registros USART mais novos (ISR/ICR/TDR/RDR, de STM32L4/F0) para os registros STM32F4 (SR/DR). Também mapeia `__nop()` → `__NOP()` |
| `Source/Includes/Mdlmsg.h` | Shim que substitui `Source/cidepe/MdlMSG.h` com as constantes e declarações necessárias |
| `Source/Includes/HdsLCD.h` | Shim de capitalização para `specialchars.c` (inclui `hdsLcd.h`) |
| `Source/Includes/HdsLcd.h` | Shim de capitalização para `MdlLcd.cpp` (inclui `hdsLcd.h`) |
| `Source/Includes/HdsDisplay.h` | Shim de capitalização para `Application.cpp` (inclui `Hdsdisplay.h`) |
| `Source/Includes/hdsGpio.h` | Shim de capitalização para `HdsDma.cpp` (inclui `HdsGpio.h`) |
| `Source/Includes/Hdsgpio.h` | Shim de capitalização para `HdsMux.cpp` (inclui `HdsGpio.h`) |
| `Source/Includes/lcd.h` | Shim: inclui `hdsLcd.h` em vez do driver LCD do PIC |
| `Source/Includes/MdlEnsaioanalogico.h` | Shim de capitalização |
| `Source/Includes/Main.h` | Shim: inclui `main.h` |
| `Source/Includes/Mdlsensor.h` | Shim: inclui `MdlSensor.h` |

> **Nota**: as funções stub em `AppMessages.cpp` (`EstadoModo0`,
> `int_sensorS0`, `clock1_isr` etc.) permitem a compilação; a lógica
> completa ainda está em `Source/cidepe/` para referência futura.

### `#pragma anon_unions`

O arquivo `Source/Includes/InventTypes.h` usa `#pragma anon_unions`
(directiva Keil). O GCC ignora pragmas desconhecidos; nenhuma alteração
de código foi necessária pois unions anônimas são suportadas em C++ e
em `-std=gnu11`.

### Pinos e clocks

O arquivo `MulticronometroUsb.ioc` está atualizado para o toolchain
STM32CubeIDE. Se precisar regenerar código via CubeMX:

1. Abra o `.ioc` no STM32CubeMX integrado ao CubeIDE.
2. Verifique a atribuição dos pinos (oscilador externo HSE 25 MHz,
   PLL → 84 MHz SYSCLK, USB FS, USART1, ADC1, DMA2).
3. Clique em **Generate Code** e selecione a aba *Project Manager*
   confirmando que o toolchain é **STM32CubeIDE**.

> **Atenção**: a regeneração pelo CubeMX sobrescreve seções fora dos
> blocos `/* USER CODE BEGIN/END */`. Faça backup antes.

### Configuração de debug (SWD)

A placa usa **PA13 (SWDIO)** e **PA14 (SWCLK)** para SWD.
Configure o debugger no CubeIDE em  
*Run → Debug Configurations → Debugger* com interface **SWD** e
reset **Connect under reset** se necessário.
