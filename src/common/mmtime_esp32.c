/*-*****************************************************************************

MMBasic for Linux (MMB4L)

mmtime_esp32.c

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

#include <assert.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>

#include "esp_timer.h"

#include "mmtime.h"

int64_t mmtime_now_ns() {
    struct timespec now;
    clock_gettime(CLOCK_REALTIME, &now);
    return SECONDS_TO_NANOSECONDS(now.tv_sec) + (int64_t) now.tv_nsec;
}

void mmtime_sleep_ns(int64_t duration_ns) {
    assert(duration_ns >= 0);
    // usleep() gives the processor away for whole ticks and busy-waits the rest.
    if (duration_ns >= 1000) usleep(duration_ns / 1000);
}

int64_t mmtime_get_cputime_ns(void) {
    // No per-process CPU time here: the time since boot is the nearest.
    return esp_timer_get_time() * 1000;
}

time_t mmtime_timegm(struct tm *t) {
    // newlib has no timegm(): days since 1970 from the civil date (Howard Hinnant's algorithm).
    int64_t y = (int64_t) t->tm_year + 1900;
    int64_t m = t->tm_mon + 1;
    y += (m - 1) / 12;  // tm_mon may be out of range
    m = (m - 1) % 12 + 1;
    if (m <= 0) { m += 12; y--; }
    y -= m <= 2;
    const int64_t era = (y >= 0 ? y : y - 399) / 400;
    const int64_t yoe = y - era * 400;
    const int64_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + t->tm_mday - 1;
    const int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    const int64_t days = era * 146097 + doe - 719468;
    return (time_t) (days * 86400 + t->tm_hour * 3600 + t->tm_min * 60 + t->tm_sec);
}
