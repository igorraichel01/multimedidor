/**
 * @file   AppMessages.cpp
 * @brief  Bridge between legacy CIDEPE application layer and the STM32 build.
 *
 * Provides:
 *  - Definition of the global IDIOMA variable and Modo0 extern variables.
 *  - Stub/minimal implementations of legacy display functions that the
 *    STM32 application modules still reference.
 *
 * The original implementations lived in Source/cidepe/MdlMSG.cpp and
 * Source/cidepe/Modo0.c which use PIC-specific LCD drivers and are not
 * compiled in the CubeIDE/GCC build.
 */

#include "InventTypes.h"
#include "MdlLcd.h"
#include "HdsMux.h"
#include "Modo0.h"

/* =========================================================================
 * Global variable definitions
 * ========================================================================= */

/** Current language: 1=Portuguese, 2=English, 3=Spanish */
int IDIOMA = 1;

/* Variables declared extern in Modo0.h */
long  massa       = 0;
int   posCursor   = 0;
int   sensor      = 0;
int   Modo        = 0;
int   despresa    = 0;
int   sensor0     = 0;
int   sensor1     = 0;
int   sensor2     = 0;
int   sensor3     = 0;
int   sensor4     = 0;
uint32 timeCounter2 = 0;
uint32 timeCounter  = 0;
uint32 tempoTotal   = 0;
uint32 tempoTotal2  = 0;
uint16 black        = 0;
int   flagFimS0     = 0;
int   flagFimS1     = 0;
int   numSensores   = 2;
int   flagMostraVel = 0;
int   flag_funcao_5 = 0;

/* Variables declared extern in KBD2.h / used by MdlEnsaio.cpp */
char  tecla_valida  = 0;  /* last valid key after debounce            */
int   flagTeclado   = 0;  /* keyboard event flag                      */
int   Func          = 0;  /* current function selection               */
int16 flagEstado    = 0;  /* state machine flag from selecEstado()     */

/* portab — PIC port-B mirror variable (kept for MdlSensor.cpp ref.) */
char portab = 0;

/* =========================================================================
 * USB event display functions (called from File_Handling.c)
 * ========================================================================= */

extern "C" void telaUsbIn(void)
{
    Lcd.Write(LCD_LINHA_1, (char *)"   Flash Drive  ");
    Lcd.Write(LCD_LINHA_2, (char *)"   Inserida     ");
    Lcd.Update();
    MuxTimers.Delayms(1000);
}

extern "C" void telaUsbOut(void)
{
    Lcd.Write(LCD_LINHA_1, (char *)"   Flash Drive  ");
    Lcd.Write(LCD_LINHA_2, (char *)"   Removida     ");
    Lcd.Update();
    MuxTimers.Delayms(1000);
}

/* =========================================================================
 * Legacy screen functions referenced by MdlEnsaio.cpp
 * ========================================================================= */

extern "C" void tela990(void)
{
    Lcd.Write(LCD_LINHA_1, (char *)"ESCOLHA A FUNCAO");
    Lcd.Write(LCD_LINHA_2, (char *)"                ");
    Lcd.Update();
}

extern "C" void telaInicial_1(void)
{
    Lcd.Write(LCD_LINHA_1, (char *)" *** CIDEPE *** ");
    Lcd.Write(LCD_LINHA_2, (char *)" EQ228E  vy.13  ");
    Lcd.Update();
}

extern "C" void telaInicial_2(void)
{
    Lcd.Write(LCD_LINHA_1, (char *)"ESCOLHA A FUNCAO");
    Lcd.Write(LCD_LINHA_2, (char *)"                ");
    Lcd.Update();
}

/* =========================================================================
 * Modo0 state-machine stubs (declared in Modo0.h)
 * The full implementations are in Source/cidepe/Modo0.c which uses the
 * PIC LCD driver.  These stubs let the firmware compile and link; the
 * actual state-machine logic can be migrated to STM32 HAL in a later step.
 * ========================================================================= */

bool EstadoModo0(int16 _flagEstado)
{
    (void)_flagEstado;
    return false;
}

bool EstadoModo1(int16 _flagEstado)
{
    (void)_flagEstado;
    return false;
}

bool EstadoModo2(int16 _flagEstado)
{
    (void)_flagEstado;
    return false;
}

void modo2_escreveTempo_1(int16 passagem)
{
    (void)passagem;
}

void modo2_escreveFreq_1(int16 passagem)
{
    (void)passagem;
}

/* =========================================================================
 * KBD2 / Fluxo stubs (MdlEnsaio.cpp calls these from the cidepe layer)
 * ========================================================================= */

/** selecEstado990 — selects the current state based on key press.
 *  Stub always returns false (state unchanged). */
int16 selecEstado990(char _teclado)
{
    (void)_teclado;
    return 0;
}

/** Timer helpers declared extern in MdlEnsaio.cpp.
 *  Full implementation drives TIM hardware; stubs satisfy the linker. */
void startTimer(void) {}
void stopTimer(void)  {}

/* =========================================================================
 * Sensor interrupt stubs (MdlSensor.cpp / HAL_GPIO_EXTI_Callback)
 * ========================================================================= */

/** int_sensorS0 — digital sensor 0 edge interrupt.
 *  Stub satisfies the linker; real implementation is in cidepe/Modo0.c. */
void int_sensorS0(bool bBorda)
{
    (void)bBorda;
}

/** int_sensores — multi-sensor edge interrupt. */
void int_sensores(void) {}

/** clock1_isr — 1 ms timer ISR callback (TIM1). */
void clock1_isr(void) {}
