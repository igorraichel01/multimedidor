# Multicronômetro USB — STM32CubeIDE Project

Firmware for the **Multicronômetro USB** board based on **STM32F401CCU6** (UFQFPN48).  
Peripherals: USB OTG FS Host (MSC), FATFS, ADC1 with DMA, USART1 half-duplex, LCD 4-bit parallel, keyboard matrix.

---

## Hardware Summary

| Signal | Pin | Description |
|---|---|---|
| USB D− / D+ | PA11 / PA12 | USB OTG FS Host |
| USART1 TX | PB6 | Half-duplex @ 57 600 baud |
| ADC Sensor 0–4 | PA7, PA1, PA4, PA5, PB0 | Analog inputs via DMA2 Stream0 |
| LCD Enable | PA8 | LCD control |
| LCD R/W | PA9 | LCD control |
| LCD R/S | PA10 | LCD control |
| LCD D4–D7 | PB12–PB15 | LCD data |
| Keyboard rows | PB7, PB8 | Matrix output |
| Keyboard cols | PB1, PB2, PB9, PB10 | Matrix input |
| LED | PC13 | Status LED (open-drain) |

**Clock:** HSE 25 MHz → PLL → SYSCLK 84 MHz · PLLQ/7 = 48 MHz USB clock.

---

## Prerequisites

| Tool | Version |
|---|---|
| STM32CubeIDE | ≥ 1.10 (includes GCC ARM toolchain) |
| ST-LINK/V2 driver | latest |

> **Windows caveats**  
> - Keep the workspace/project path **short and free of spaces or special characters** (e.g. `C:\work\multimedidor`).  
> - **Do not** place the workspace inside OneDrive or any folder that syncs while building — file-locking causes random build failures.  
> - No external `make` utility is needed. STM32CubeIDE uses its own integrated build system.

---

## Opening and Building in STM32CubeIDE

### 1 — Clone the repository

```bat
git clone https://github.com/igorraichel01/multimedidor.git
```

Keep the path short (e.g. `C:\work\multimedidor`).

### 2 — Import the project

1. Open **STM32CubeIDE**.  
2. When prompted for a workspace, choose a **short path without spaces** (e.g. `C:\work\cubeide-ws`).  
3. Go to **File → Open Projects from File System…**  
4. Click **Directory…** and select the repository root (`multimedidor/`).  
5. Make sure **MulticronometroUsb** is checked, then click **Finish**.

> The project name in the IDE is `MulticronometroUsb` (matches the `.project` file).

### 3 — (Optional) Regenerate code from the .ioc

Only needed if you change peripherals or clocks:

1. Double-click `MulticronometroUsb.ioc` in the Project Explorer.  
2. Make desired changes in the CubeMX perspective.  
3. Click **Project → Generate Code** (or the gear icon).  
4. Choose **"Keep user code"** when asked — your code in `/* USER CODE BEGIN */` blocks is preserved.

> Generated files land in `Core/Src`, `Core/Inc`, `FATFS/`, `USB_HOST/`, and `Drivers/`.  
> Do **not** manually edit files between `/* USER CODE BEGIN Foo */` and `/* USER CODE END Foo */` markers unless you know they will be preserved on the next regeneration.

### 4 — Build Debug

1. In the **Project Explorer**, right-click **MulticronometroUsb**.  
2. Select **Build Configurations → Set Active → Debug**.  
3. Press **Ctrl+B** (or **Project → Build All**).  
4. Output ELF and HEX appear in `Debug/`.

### 5 — Flash and Debug

1. Connect your ST-LINK/V2 to the SWD header (SWDIO = PA13, SWCLK = PA14).  
2. Right-click the project → **Debug As → STM32 Cortex-M C/C++ Application**.  
3. CubeIDE flashes and halts at `main()`.  
4. Press **F8** (Resume) to run.

To flash without debugging:  
**Run → Run As → STM32 Cortex-M C/C++ Application**

> **Programmer note:** The `.ioc` linker-script entry `STM32F401CCUx_FLASH.ld` maps  
> FLASH = 256 KB @ 0x0800_0000, SRAM = 64 KB @ 0x2000_0000, consistent with the STM32F401CC.

---

## Project Structure

```
MulticronometroUsb/
├── Core/
│   ├── Inc/              HAL conf, main.h, interrupt headers
│   ├── Src/              main.c, HAL MSP, interrupt handlers, system_stm32f4xx.c
│   └── Startup/          startup_stm32f401xc.s  ← GCC startup (CubeIDE)
├── Drivers/
│   ├── CMSIS/            ARM CMSIS + ST device headers
│   └── STM32F4xx_HAL_Driver/  STM32F4 HAL source
├── FATFS/
│   ├── App/              fatfs.c / fatfs.h
│   └── Target/           usbh_diskio.c / ffconf.h
├── Middlewares/
│   ├── Third_Party/FatFs/    FatFs r0.14 source
│   └── ST/STM32_USB_Host_Library/  USB Host Core + MSC class
├── USB_HOST/
│   ├── App/              usb_host.c / usb_host.h
│   └── Target/           usbh_conf.c / usbh_conf.h
├── Source/
│   ├── Includes/         Application header files
│   ├── Hds/              Hardware driver layer (GPIO, LCD, UART, DMA, …)
│   ├── Mdl/              Model layer (sensors, ensaio, LCD model, …)
│   ├── Application.cpp   Top-level application entry point
│   └── File_Handling.c   USB MSC / FATFS file operations
├── MDK-ARM/              Legacy Keil project files (kept for reference, excluded from CubeIDE build)
├── MulticronometroUsb.ioc   CubeMX configuration (open in CubeIDE to regenerate)
├── STM32F401CCUx_FLASH.ld   GCC linker script (256 KB Flash / 64 KB RAM)
├── .project              Eclipse/CubeIDE project descriptor
└── .cproject             CubeIDE managed-build configuration (Debug + Release)
```

---

## Build Configurations

| Configuration | Optimization | Defines | Output |
|---|---|---|---|
| **Debug** | `-O0` | `USE_HAL_DRIVER`, `STM32F401xC`, `DEBUG` | `Debug/MulticronometroUsb.elf` |
| **Release** | `-O2` | `USE_HAL_DRIVER`, `STM32F401xC`, `NDEBUG` | `Release/MulticronometroUsb.elf` |

Both configurations use `-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard --specs=nano.specs`.

---

## Migrating from the Previous Keil / MDK-ARM Setup

The `MDK-ARM/` folder contains the original Keil `.uvprojx` and `.uvoptx` files. They are **excluded** from the CubeIDE build source scan and are kept only for historical reference.  
If you previously used the Keil project, **use the `.ioc` file and CubeIDE workflow described above instead**.

---

## Troubleshooting

| Symptom | Fix |
|---|---|
| *"Nothing to build for project MulticronometroUsb"* | This means CDT could not find source files. Cause: project was not refreshed after import. Fix: right-click the project → **Refresh** (F5), then **Project → Clean…**, then **Ctrl+B**. If it persists, close the project and re-import via **File → Open Projects from File System…** |
| *"Unable to generate command line"* in CDT | Ensure the project has the STM32CubeIDE nature. Re-import from File System if needed. |
| Build fails with *make not found* | STM32CubeIDE's managed build does not need `make` on PATH. Verify the active build configuration is **Debug** or **Release** (not a custom external Makefile target). |
| USB device not detected | Confirm VBUS power supply. The STM32F401 does not supply VBUS internally; external +5 V on PA11/PA12 VBUS pin is required. |
| SWD connection refused | Check ST-LINK driver version and SWD cable continuity (PA13 SWDIO, PA14 SWCLK, GND). |
