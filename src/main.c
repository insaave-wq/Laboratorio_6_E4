/*********************************************************************************************************************
Copyright 2026
Facultad de Ciencias Exactas y Tecnología
Universidad Nacional de Tucuman
http://www.microprocesadores.unt.edu.ar/

Copyright 2026, Ignacio Nicolás Saavedra <insaave@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*************************************************************************************************/

/** @file main.c
 ** @brief Implementación principal del programa para controlar el poncho
 **/

/* === Headers files inclusions ================================================================ */

#include "bsp.h"

/* === Macros definitions ====================================================================== */

/* === Private data type declarations ========================================================== */

/* === Private function declarations =========================================================== */

/* === Private variable definitions ============================================================ */

/* === Public variable definition  ============================================================= */

/* === Private function definitions ============================================================ */

/* === Public function implementation ========================================================== */

int main(void) {
    uint8_t in[4] = {6, 7, 6, 7};
    uint16_t frecuencia = 0;

    board_t placa = BoardCreate();

    DisplayWriteBCD(placa->display, in, sizeof(in));

    while (true) {
        if (DigitalInputHasActivated(placa->accept) == true) {
            if (frecuencia == 0) {
                frecuencia = 100;
            } else if (frecuencia == 100) {
                frecuencia = 250;
            } else {
                frecuencia = 0;
            }
            DisplayFlashDigits(placa->display, 0, 3, frecuencia);
        }

        if (DigitalInputHasActivated(placa->cancel)) {
            DisplayToggleDots(placa->display, 0, 3);
        }

        if (DigitalInputHasActivated(placa->F1)) {
            in[3] = (in[3] + 1) % 10;
            DisplayWriteBCD(placa->display, in, sizeof(in));
        }

        if (DigitalInputHasActivated(placa->F2)) {
            in[2] = (in[2] + 1) % 10;
            DisplayWriteBCD(placa->display, in, sizeof(in));
        }

        if (DigitalInputHasActivated(placa->F3)) {
            in[1] = (in[1] + 1) % 10;
            DisplayWriteBCD(placa->display, in, sizeof(in));
        }

        if (DigitalInputHasActivated(placa->F4)) {
            in[0] = (in[0] + 1) % 10;
            DisplayWriteBCD(placa->display, in, sizeof(in));
        }

        for (int i = 0; i < 660; i++) {
            for (int delay = 0; delay < 1000; delay++) {
                __asm("NOP");
            }
            DisplayRefresh(placa->display);
        }
    }
};

/* === End of documentation ==================================================================== */
