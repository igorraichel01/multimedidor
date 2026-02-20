/*
 * Mdlmsg.h — compatibility shim for GCC build
 *
 * The original header (Source/cidepe/MdlMSG.h) belongs to the legacy
 * CIDEPE project and is not compiled in the CubeIDE build.
 * This header provides the symbols from MdlMSG.h that the STM32 application
 * modules still reference, without pulling in any PIC-specific code.
 *
 * All const char arrays have internal C++ linkage (one copy per TU).
 */
#ifndef MDLMSG_H_
#define MDLMSG_H_

#include "InventTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Language selection (1=PT, 2=EN, 3=ES) — defined in AppMessages.cpp */
extern int IDIOMA;

/* ---- Generic LCD message strings used across multiple modules ---------- */

/* Bidirectional navigation arrow strip */
static const char MSG__MENOR__MAIOR[17] = {"<              >"};

/* Left navigation strip */
static const char MSG__MENOR[17] = {"<               "};

/* Empty line (used to clear LCD row 2) */
static const char MSG__LIMPA_LINHA_2[17] = {"                "};

/* Generic OK message */
static const char MSG_OK[17] = {"       ok       "};

/* No USB drive inserted */
static const char MSG_NO_PENDRIVEUSB[3][17] = {
    {"Inserir pendrive"}, {" No Flash Drive "}, {"Sin Unidad flash"}
};

/* Yes/No prompt */
static const char MSG__NAO__SIM[3][17] = {
    {" nao        sim "}, {" no         yes "}, {" no          si "}
};

/* Start experiment prompt */
static const char MSG100_1[3][17] = {
    {"INICIE EXPERIM. "}, {"START EXPERIMENT"}, {"INICIAR EXPERIM."}
};

/* ---- USB connection/disconnection display helpers ---------------------- */
void telaUsbIn(void);
void telaUsbOut(void);

/* ---- Legacy screen/state functions (implemented in AppMessages.cpp) --- */
void tela990(void);
void telaInicial_1(void);
void telaInicial_2(void);

#ifdef __cplusplus
}
#endif

#endif /* MDLMSG_H_ */
