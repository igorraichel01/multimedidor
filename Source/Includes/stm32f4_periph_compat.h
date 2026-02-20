/**
 * @file   stm32f4_periph_compat.h
 * @brief  Compatibility macros mapping STM32L4/F0/G0 peripheral register
 *         names to their STM32F4 equivalents, and Keil ARM intrinsics to
 *         their CMSIS-GCC counterparts.
 *
 * HdsComm.cpp was written against the newer USART peripheral (STM32L4/F0)
 * that has ISR/ICR/TDR/RDR registers.  STM32F4 uses SR/DR instead.
 * Including this header before the driver code restores compatibility.
 *
 * Applied to: Source/Hds/HdsComm.cpp (via Source/Includes/HdsComm.h)
 * Also included by HdsGpio.h and others that need Keil/GCC intrinsic compat.
 */
#ifndef STM32F4_PERIPH_COMPAT_H_
#define STM32F4_PERIPH_COMPAT_H_

/* ---- Keil ARM intrinsics → CMSIS-GCC equivalents ----------------------- */
/* CMSIS-Core already defines __NOP(), __WFI() etc. for GCC.
 * Map the lowercase Keil variants used in the project source. */
#ifndef __nop
#  define __nop()   __NOP()
#endif
#ifndef __wfi
#  define __wfi()   __WFI()
#endif
#ifndef __wfe
#  define __wfe()   __WFE()
#endif

#ifdef STM32F401xC

/* ---- USART register aliases -------------------------------------------- */
/* STM32F4 uses a single SR+DR pair instead of ISR/ICR/TDR/RDR */
#ifndef ISR
#  define ISR    SR    /* Interrupt Status Register → Status Register      */
#endif
#ifndef TDR
#  define TDR    DR    /* Transmit Data Register   → Data Register         */
#endif
#ifndef RDR
#  define RDR    DR    /* Receive Data Register    → Data Register         */
#endif
/* ICR does not exist on F4; map it to SR so field writes become no-ops
 * (USART_ICR_* constants below are all 0, so |= 0 has no effect).       */
#ifndef ICR
#  define ICR    SR
#endif

/* ---- USART ISR flag aliases -------------------------------------------- */
#ifndef USART_ISR_RXNE
#  define USART_ISR_RXNE    USART_SR_RXNE
#endif
#ifndef USART_ISR_TXE
#  define USART_ISR_TXE     USART_SR_TXE
#endif
#ifndef USART_ISR_TC
#  define USART_ISR_TC      USART_SR_TC
#endif
#ifndef USART_ISR_FE
#  define USART_ISR_FE      USART_SR_FE
#endif
#ifndef USART_ISR_ORE
#  define USART_ISR_ORE     USART_SR_ORE
#endif
#ifndef USART_ISR_NE
#  define USART_ISR_NE      USART_SR_NE
#endif
/* Character Match Flag — not available on STM32F4 */
#ifndef USART_ISR_CMF
#  define USART_ISR_CMF     0x00000000U
#endif

/* ---- USART ICR flag aliases (all 0 → no-op on F4) --------------------- */
#ifndef USART_ICR_NCF
#  define USART_ICR_NCF     0x00000000U
#endif
#ifndef USART_ICR_FECF
#  define USART_ICR_FECF    0x00000000U
#endif
#ifndef USART_ICR_ORECF
#  define USART_ICR_ORECF   0x00000000U
#endif
#ifndef USART_ICR_TCCF
#  define USART_ICR_TCCF    0x00000000U
#endif

/* ---- RCC GPIO clock aliases -------------------------------------------- */
/* STM32F4 uses AHB1ENR, not the AHBENR used on STM32F0/F1 */
#ifndef AHBENR
#  define AHBENR    AHB1ENR
#endif
#ifndef RCC_AHBENR_GPIOCEN
#  define RCC_AHBENR_GPIOCEN    RCC_AHB1ENR_GPIOCEN
#endif
#ifndef RCC_AHBENR_GPIOAEN
#  define RCC_AHBENR_GPIOAEN    RCC_AHB1ENR_GPIOAEN
#endif
#ifndef RCC_AHBENR_GPIOBEN
#  define RCC_AHBENR_GPIOBEN    RCC_AHB1ENR_GPIOBEN
#endif
#ifndef RCC_AHBENR_GPIODEN
#  define RCC_AHBENR_GPIODEN    RCC_AHB1ENR_GPIODEN
#endif
#ifndef RCC_AHBENR_GPIOEEN
#  define RCC_AHBENR_GPIOEEN    RCC_AHB1ENR_GPIOEEN
#endif

#endif /* STM32F401xC */
#endif /* STM32F4_PERIPH_COMPAT_H_ */
