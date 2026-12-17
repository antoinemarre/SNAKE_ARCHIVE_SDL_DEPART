#ifndef TYPEBOITESAISIE_H_INCLUDED
#define TYPEBOITESAISIE_H_INCLUDED

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef struct
{
    char text[265];
    int length;
    int cursorVisible;
    int x,y,w,h;
    int active;
    TTF_Font* font;

} type_BoiteSaisie;


#endif // TYPEBOITESAISIE_H_INCLUDED
