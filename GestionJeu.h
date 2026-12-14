#ifndef GESTIONJEU_H_INCLUDED
#define GESTIONJEU_H_INCLUDED

#include <SDL3/SDL.h>

void gestion_partie(SDL_Event event);
void SP_Dessiner_Bouton_Retour_Menu(void);
void SP_Dessiner_Menu_Skin(void);
void SP_Gestion_Evenements_Menu_Jeu(SDL_Event evenement, int* etatMenu);
void SP_Gestion_Evenements_Menu_Skin(SDL_Event evenement, int* etatMenu);

#endif // GESTIONJEU_H_INCLUDED
