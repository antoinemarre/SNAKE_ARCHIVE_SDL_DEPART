#ifndef GESTIONJEU_H_INCLUDED
#define GESTIONJEU_H_INCLUDED

#include <SDL3/SDL.h>

void gestion_jeu(SDL_Event event, int* etatMenu);
void SP_Demarrer_Nouvelle_Partie(void);
void SP_Mettre_A_Jour_Jeu(int difficulte, int* etatMenu);
void SP_Definir_Texture_Objet(int objet, SDL_Texture* texture);
SDL_Texture* SP_Obtenir_Texture_Objet(int objet);
int SP_Position_Serpent_Couvre(int x, int y, int taille);
int SP_Tete_Proche_Centre_Objet(int objetX, int objetY);
void SP_Gestion_Evenements_Game_Over(SDL_Event evenement, int* etatMenu);
void SP_Dessiner_Ecran_Game_Over(void);
void SP_Dessiner_Bouton_Retour_Menu(void);
void SP_Gestion_Evenements_Menu_Jeu(SDL_Event evenement, int* etatMenu);
void dessiner_tete(void);

#endif // GESTIONJEU_H_INCLUDED
