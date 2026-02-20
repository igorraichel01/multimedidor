##########################################################################
# Makefile — MulticronometroUsb / STM32F401CCUx
# arm-none-eabi-gcc command-line build
##########################################################################

TARGET  = MulticronometroUsb
BUILD_DIR = build

# ── Toolchain ────────────────────────────────────────────────────────────
PREFIX  = arm-none-eabi-
CC      = $(PREFIX)gcc
CXX     = $(PREFIX)g++
AS      = $(PREFIX)gcc -x assembler-with-cpp
CP      = $(PREFIX)objcopy
SZ      = $(PREFIX)size

HEX = $(BUILD_DIR)/$(TARGET).hex
BIN = $(BUILD_DIR)/$(TARGET).bin
ELF = $(BUILD_DIR)/$(TARGET).elf

# ── CPU flags ────────────────────────────────────────────────────────────
CPU     = -mcpu=cortex-m4
FPU     = -mfpu=fpv4-sp-d16
FLOAT   = -mfloat-abi=hard
MCU     = $(CPU) -mthumb $(FPU) $(FLOAT)

# ── C sources ────────────────────────────────────────────────────────────
C_SOURCES = \
  Core/Src/main.c \
  Core/Src/stm32f4xx_it.c \
  Core/Src/stm32f4xx_hal_msp.c \
  Core/Src/system_stm32f4xx.c \
  Source/File_Handling.c \
  Source/Hds/Retarget.c \
  FATFS/App/fatfs.c \
  FATFS/Target/usbh_diskio.c \
  USB_HOST/App/usb_host.c \
  USB_HOST/Target/usbh_conf.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_adc.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_adc_ex.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_cortex.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_dma.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_dma_ex.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_exti.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_flash.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_flash_ex.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_flash_ramfunc.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_gpio.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_hcd.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_pwr.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_pwr_ex.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc_ex.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_tim.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_tim_ex.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_uart.c \
  Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_usb.c \
  Middlewares/Third_Party/FatFs/src/ff.c \
  Middlewares/Third_Party/FatFs/src/ff_gen_drv.c \
  Middlewares/Third_Party/FatFs/src/diskio.c \
  Middlewares/Third_Party/FatFs/src/option/syscall.c \
  Middlewares/Third_Party/FatFs/src/option/ccsbcs.c \
  Middlewares/ST/STM32_USB_Host_Library/Core/Src/usbh_core.c \
  Middlewares/ST/STM32_USB_Host_Library/Core/Src/usbh_ctlreq.c \
  Middlewares/ST/STM32_USB_Host_Library/Core/Src/usbh_ioreq.c \
  Middlewares/ST/STM32_USB_Host_Library/Core/Src/usbh_pipes.c \
  Middlewares/ST/STM32_USB_Host_Library/Class/MSC/Src/usbh_msc.c \
  Middlewares/ST/STM32_USB_Host_Library/Class/MSC/Src/usbh_msc_bot.c \
  Middlewares/ST/STM32_USB_Host_Library/Class/MSC/Src/usbh_msc_scsi.c

# ── C++ sources ───────────────────────────────────────────────────────────
CXX_SOURCES = \
  Source/AppMessages.cpp \
  Source/Application.cpp \
  Source/Hds/HdsComm.cpp \
  Source/Hds/HdsDma.cpp \
  Source/Hds/HdsGpio.cpp \
  Source/Hds/HdsIFlash.cpp \
  Source/Hds/HdsMux.cpp \
  Source/Hds/Hdsdisplay.cpp \
  Source/Hds/Hdsteclado.cpp \
  Source/Hds/hdsLcd.cpp \
  Source/Mdl/MdlCalib.cpp \
  Source/Mdl/MdlEnsaio.cpp \
  Source/Mdl/MdlEnsaioAnalogico.cpp \
  Source/Mdl/MdlLcd.cpp \
  Source/Mdl/MdlSaveDigital.cpp \
  Source/Mdl/MdlSensor.cpp \
  Source/Mdl/MdlSensorAnalog.cpp \
  Source/Mdl/MdlTimeEvents.cpp \
  Source/Mdl/MdlUtil.cpp

# ── Assembly startup ──────────────────────────────────────────────────────
ASM_SOURCES = Core/Startup/startup_stm32f401xc.s

# ── Defines ───────────────────────────────────────────────────────────────
C_DEFS = \
  -DUSE_HAL_DRIVER \
  -DSTM32F401xC \
  -DDEBUG

# ── Include paths ─────────────────────────────────────────────────────────
C_INCLUDES = \
  -ICore/Inc \
  -ISource \
  -ISource/Includes \
  -ISource/cidepe \
  -IDrivers/STM32F4xx_HAL_Driver/Inc \
  -IDrivers/STM32F4xx_HAL_Driver/Inc/Legacy \
  -IDrivers/CMSIS/Device/ST/STM32F4xx/Include \
  -IDrivers/CMSIS/Include \
  -IMiddlewares/Third_Party/FatFs/src \
  -IMiddlewares/ST/STM32_USB_Host_Library/Core/Inc \
  -IMiddlewares/ST/STM32_USB_Host_Library/Class/MSC/Inc \
  -IFATFS/Target \
  -IFATFS/App \
  -IUSB_HOST/App \
  -IUSB_HOST/Target

# ── Compiler flags ────────────────────────────────────────────────────────
CFLAGS  = $(MCU) $(C_DEFS) $(C_INCLUDES) -std=gnu11 -Wall -fdata-sections -ffunction-sections -Og -g3
CXXFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) -std=gnu++14 -fno-rtti -fno-exceptions -Wall -fdata-sections -ffunction-sections -Og -g3
ASFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) -Wall -fdata-sections -ffunction-sections

# ── Linker ────────────────────────────────────────────────────────────────
LDSCRIPT = STM32F401CCUx_FLASH.ld
LIBS     = -lc -lm -lnosys
LIBDIR   =
LDFLAGS  = $(MCU) -specs=nano.specs -T$(LDSCRIPT) $(LIBDIR) $(LIBS) -Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--cref -Wl,--gc-sections

# ── Build rules ───────────────────────────────────────────────────────────
all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

# Object files
OBJECTS  = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(CXX_SOURCES:.cpp=.o)))
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))

vpath %.c   $(sort $(dir $(C_SOURCES)))
vpath %.cpp $(sort $(dir $(CXX_SOURCES)))
vpath %.s   $(sort $(dir $(ASM_SOURCES)))

$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) -Wa,-a,-ad,-alms=$(BUILD_DIR)/$(notdir $(<:.c=.lst)) $< -o $@

# Some .c files include C++ headers and must be compiled with g++
$(BUILD_DIR)/main.o: Core/Src/main.c Makefile | $(BUILD_DIR)
	$(CXX) -c $(CXXFLAGS) -x c++ $< -o $@

$(BUILD_DIR)/File_Handling.o: Source/File_Handling.c Makefile | $(BUILD_DIR)
	$(CXX) -c $(CXXFLAGS) -x c++ $< -o $@

$(BUILD_DIR)/%.o: %.cpp Makefile | $(BUILD_DIR)
	$(CXX) -c $(CXXFLAGS) $< -o $@

$(BUILD_DIR)/%.o: %.s Makefile | $(BUILD_DIR)
	$(AS) -c $(ASFLAGS) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile
	$(CXX) $(OBJECTS) $(LDFLAGS) -o $@
	$(SZ) $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(CP) -O ihex $< $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(CP) -O binary -S $< $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	-rm -fR $(BUILD_DIR)

.PHONY: all clean
