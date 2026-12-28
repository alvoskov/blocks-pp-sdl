/**
 * @file runtime.c
 * @brief Cross-platform implementations of timers and pseudorandom
 * number generators.
 * @copyright Developed by A.L. Voskov.
 *
 * Distributed under The Unlicense license.
 */
#include "runtime.h"

#ifdef _WIN32
#include <windows.h>
#elif defined(__WATCOMC__) && defined(__DOS__)
#include <i86.h>
#include <dos.h>
#include <conio.h>
#else
#include <unistd.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

static inline uint16_t rotl16(uint16_t x, int r)
{
    return (uint16_t) ( (x << r) | (x >> ((-r) & 15)) );
}

typedef struct {
    uint16_t s[3];
} Xoroshiro48w16PPPState;

/**
 * @brief Generates the next 16 bits.
 * @details The `++` variant (without the `+ obj->s[1]` in the output function)
 * fails PractRand at 1 TiB, passes BigCrush.
 */
static inline uint16_t Xoroshiro48w16PPPState_get_bits(Xoroshiro48w16PPPState *obj)
{
    const uint16_t s0 = obj->s[0];
    const uint16_t res = (uint16_t) (rotl16((uint16_t) (s0 + obj->s[2]), 5) + s0 + obj->s[1]);
    const uint16_t s0x2 = (uint16_t) (s0 ^ obj->s[2]);
    obj->s[0] = obj->s[1];
    obj->s[1] = (uint16_t) (rotl16(s0, 7) ^ s0x2 ^ (s0x2 << 6));
    obj->s[2] = rotl16(s0x2, 2);
    return res;
}

static Xoroshiro48w16PPPState prng_state = {{0xABCD, 0, 0}};

void tp_randomize(void)
{
    const uint64_t s = (uint64_t) time(NULL) ^ (uint64_t) tp_timer_ms();
    prng_state.s[0] = (uint16_t) (s >> 32);
    prng_state.s[1] = (uint16_t) (s >> 16);
    prng_state.s[2] = (uint16_t) s;
    if (prng_state.s[0] == 0 && prng_state.s[1] == 0 && prng_state.s[2] == 0) {
        prng_state.s[0] = 0x1234;
        prng_state.s[1] = 0x5678;
        prng_state.s[2] = 0xABCD;
    }
    for (int i = 0; i < 16; i++) {
        (void) Xoroshiro48w16PPPState_get_bits(&prng_state);
    }
}

uint16_t tp_random(uint16_t range)
{
    const uint16_t u = Xoroshiro48w16PPPState_get_bits(&prng_state);
    if (range == 0) return 0;
    return (uint16_t)((u * (unsigned long)range) >> 16);
}

/**
 * @brief An exact delay in microseconds.
 * @details Note: it doesn't call SDL screen refreshing.
 */
void tp_delay_us(unsigned long microseconds)
{
    if (microseconds == 0) return;
#ifdef __EMSCRIPTEN__
    const double sleep_sec = (double)microseconds / 1000000.0;
    emscripten_sleep(sleep_sec);
#elif defined(_WIN32)
    static LARGE_INTEGER freq = {0};
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }

    LARGE_INTEGER start, now;
    QueryPerformanceCounter(&start);
    unsigned long long target_ticks = start.QuadPart + (
        (unsigned long long) microseconds * freq.QuadPart) / 1000000ULL;
    /* 1. It the delay is longer than 2 ms and we use Windows 10 and higher
          then sleep the thread using the high resolution timer */
#ifdef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
    if (microseconds > 2000) {
        HANDLE timer = CreateWaitableTimerExW(NULL,
            NULL,
            CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
            TIMER_ALL_ACCESS);
        if (timer) {
            /* Relative time in 100 ns intervals (negative value means relative time).
             * Leave 1.5 ms for overhead: QPC will wait for the rest of the interval */
            LARGE_INTEGER due_time;
            due_time.QuadPart = -((LONGLONG)(microseconds - 1500) * 10LL);

            if (SetWaitableTimer(timer, &due_time, 0, NULL, NULL, FALSE)) {
                WaitForSingleObject(timer, INFINITE);
            }
            CloseHandle(timer);
        }
    }
#endif
    /* 2. The final wait of the last 1.5 ms using QueryPerformanceCounter */
    do {
        #ifdef YieldProcessor
        YieldProcessor();
        #endif
        QueryPerformanceCounter(&now);
    } while ((unsigned long long)now.QuadPart < target_ticks);
#elif defined(__WATCOMC__) && defined(__DOS__)
    union REGS r;
    r.h.ah = 0x86;
    r.w.cx = (uint16_t)(microseconds >> 16);
    r.w.dx = (uint16_t)(microseconds & 0xFFFF);
    #ifdef __386__
        int386(0x15, &r, &r);
    #else
        int86(0x15, &r, &r);
    #endif
#else
    usleep(microseconds);
#endif
}

/**
 * @brief High-resolution delay function.
 * @param ms Delay, milliseconds.
 */
void tp_delay(unsigned int ms)
{
    tp_delay_us((unsigned long)ms * 1000ULL);
}


unsigned long long tp_timer_ms(void)
{
#ifdef _WIN32
    LARGE_INTEGER now, freq;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&now);
    return (unsigned long long) (
        1000.0*(double)now.QuadPart / (double)freq.QuadPart
    );
#elif defined(__WATCOMC__) && defined(__DOS__)
    const unsigned long far *bios_ticks = (const unsigned long far *)MK_FP(0x0040, 0x006C);
    return (unsigned long long) (*bios_ticks) * 55U;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (unsigned long long)ts.tv_sec * 1000ULL + (unsigned long long)ts.tv_nsec / 1000000ULL;
#endif
}
