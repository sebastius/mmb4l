/*-*****************************************************************************

MMBasic for Linux (MMB4L)

console_esp32.c

Copyright 2021-2026 Geoff Graham, Peter Mather and Thomas Hugo Williams.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice,
   this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holders nor the names of its contributors
   may be used to endorse or promote products derived from this software
   without specific prior written permission.

4. The name MMBasic be used when referring to the interpreter in any
   documentation and promotional material and the original copyright message
   be displayed on the console at startup (additional copyright messages may
   be added).

5. All advertising materials mentioning features or use of this software must
   display the following acknowledgement: This product includes software
   developed by Geoff Graham, Peter Mather and Thomas Hugo Williams.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*******************************************************************************/

// The console on the ESP32-P4 (WHY2025 badge): MMBasic draws it on the screen
// (OPTION CONSOLE SCREEN, as on the PicoCalc). This side is the USB/UART log:
// output is copied there and there is no terminal to ask for a size.

#include <stdio.h>

#include "console_private.h"
#include "error.h"

static ConsoleState *self;

MmResult console_init_platform(ConsoleState *_self) {
    self = _self;
    self->width = 80;
    self->height = 24;
    RETURN_RESULT(kOk);
}

MmResult console_term_platform(void) {
    RETURN_RESULT(kOk);
}

void console_putc_raw(char c) {
    (void) putc(c, stdout);
}

void console_putc_raw_n(const char *p, int count) {
    (void) fwrite(p, 1, count, stdout);
}

MmResult console_sync_cursor_pos(int timeout_ms) {
    return kOk;
}

MmResult console_sync_size(int timeout_ms) {
    if (self) {
        self->width = 80;
        self->height = 24;
    }
    return kOk;
}
