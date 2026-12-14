#ifndef GESTIONJEU_H_INCLUDED
#define GESTIONJEU_H_INCLUDED

#include <SDL3/SDL.h>

void gestion_jeu(SDL_Event event, int* etatMenu);
void SP_Demarrer_Nouvelle_Partie(void);
void SP_Fermer_Sons(void);
void SP_Definir_Texture_Objet(int objet, SDL_Texture* texture);
SDL_Texture* SP_Obtenir_Texture_Objet(int objet);
void SP_Gestion_Evenements_Game_Over(SDL_Event evenement, int* etatMenu);
void SP_Dessiner_Ecran_Game_Over(void);
void SP_Dessiner_Bouton_Retour_Menu(void);
void SP_Gestion_Evenements_Menu_Jeu(SDL_Event evenement, int* etatMenu);
void dessiner_tete(int difficulte, int* etatMenu);

#endif // GESTIONJEU_H_INCLUDED
