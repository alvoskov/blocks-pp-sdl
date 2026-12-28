/**
 * @file runtime.h
 * @brief Cross-platform implementations of timers and pseudorandom
 * number generators.
 * @copyright Developed by A.L. Voskov.
 *
 * Distributed under The Unlicense license.
 */
#ifndef RUNTIME_H_
#define RUNTIME_H_
#include <stddef.h>

#ifndef __WATCOMC__
#define TP_USE_SDL
#endif

void tp_randomize(void);
unsigned short tp_random(unsigned short range);
void tp_delay_us(unsigned long microseconds);
void tp_delay(unsigned int ms);
unsigned long long tp_timer_ms(void);

#endif
