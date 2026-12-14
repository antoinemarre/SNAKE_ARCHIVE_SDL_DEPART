#ifndef GESTIONSKIN_H_INCLUDED
#define GESTIONSKIN_H_INCLUDED

#include <SDL3/SDL.h>

void SP_Dessiner_Menu_Skin(void);
void SP_Gestion_Evenements_Menu_Skin(SDL_Event evenement, int* etatMenu);
void SP_Reinitialiser_Corps_Skin(void);

#endif // GESTIONSKIN_H_INCLUDED
