/*-*****************************************************************************

MMBasic for Linux (MMB4L)

keybuf_esp32.c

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

// Keyboard input on the ESP32-P4 (WHY2025 badge). The badge's own keyboard
// arrives as SDL events (see components/sdlshim). This thread reads the USB/UART
// console as well, so MMBasic can be typed at from a computer.

#include <fcntl.h>
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>

#include <SDL.h>

#include "keybuf.h"
#include "keybuf_private.h"

bool keybuf_isatty(void) {
    return true;
}

/**
 * Blocks until a character is available on STDIN then returns it.
 * Returns the character, or -1 when the thread is asked to pause or stop.
 */
int keybuf_read_char(void) {
    static bool nonblocking = false;
    if (!nonblocking) {
        int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
        if (flags >= 0) (void) fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
        nonblocking = true;
    }
    while (SDL_AtomicGet(&keybuf_state) == KEYBUF_RUNNING) {
        char ch;
        if (read(STDIN_FILENO, &ch, 1) == 1) {
            if (ch == '\n') ch = '\r';  // terminals send LF for Enter over the log port
            if (ch == 0x1e) {  // Ctrl-^ text Ctrl-_: the text typed on the badge's keyboard, for testing
                static char text[256];
                size_t n = 0;
                while (n < sizeof(text) - 1 && SDL_AtomicGet(&keybuf_state) == KEYBUF_RUNNING) {
                    char c;
                    if (read(STDIN_FILENO, &c, 1) != 1) { SDL_Delay(5); continue; }
                    if (c == 0x1f) break;
                    text[n++] = c == '\n' ? '\r' : c;
                }
                text[n] = '\0';
                sdlshim_debug_type(text);
                continue;
            }
            if (ch == 0x1d) {  // Ctrl-]: a screenshot on the log, for testing
                static int shots = 0;
                char name[16];
                snprintf(name, sizeof(name), "s%d", ++shots);
                sdlshim_debug_shot(name);
                continue;
            }
            return (unsigned char) ch;
        }
        SDL_Delay(10);
    }
    return -1;
}
