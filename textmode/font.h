#ifndef font_h
#define font_h
#include <stdint.h>

#define DOS_NUM_CHARS 256

const uint8_t * DOS_Data8(uint8_t ch);
const uint8_t * DOS_Data16(uint8_t ch);

#endif
