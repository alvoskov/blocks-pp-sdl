#include "textmode.h"
#include "font.h"
#include <stdio.h>
#include <stdlib.h>

DOS_Attributes DOS_DefaultAttributes()
{
    DOS_Attributes attr;
    attr.fg_color = DOS_WHITE;
    attr.bg_color = DOS_BLACK;
    attr.transparent = 0;
    attr.blink = 0;
    
    return attr;
}

void
DOS_RenderChar
(   SDL_Renderer * renderer,
    int x,
    int y,
    DOS_Mode mode,
    uint8_t character)
{
    const uint8_t * data;
    
    if ( mode == DOS_MODE40 ) {
        data = DOS_Data8(character);
    } else {
        data = DOS_Data16(character);
    }
        
    for ( int y1 = 0; y1 < (int)mode; y1++, data++ ) {
        for ( int x1 = DOS_CHAR_WIDTH - 1, p = 0; x1 >= 0; x1--, p++ ) {
            if ( *data & (1 << x1) ) {
                SDL_RenderDrawPoint(renderer, x + p, y + y1);
            }
        }
    }
}

int DOS_StringWidth(const char * format, ...)
{
    va_list args;
    va_start(args, format);
    
    int len = vsnprintf(NULL, 0, format, args);
    va_end(args);
    
    return len * DOS_CHAR_WIDTH;
}



int
DOS_RenderString
(   SDL_Renderer * renderer,
    int x,
    int y,
    DOS_Mode mode,
    const char * format, ...)
{
    va_list args[2];
    va_start(args[0], format);
    va_copy(args[1], args[0]);
    
    int len = vsnprintf(NULL, 0, format, args[0]);
    char * buffer = calloc(len + 1, sizeof(char));
    vsnprintf(buffer, len + 1, format, args[1]);
    va_end(args[0]);
    va_end(args[1]);
    
    char * ch = buffer;
    int x1 = x;
    while ( *ch ) {
        DOS_RenderChar(renderer, x1, y, mode, *ch);
        ch++;
        x1 += DOS_CHAR_WIDTH;
    }
    
    free(buffer);
    
    return (len + 1) * DOS_CHAR_WIDTH;
}
