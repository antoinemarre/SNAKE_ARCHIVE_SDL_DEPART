#include <math.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "ConfigurationJeu.h"
#include "MesTypes.h"
#include "VariablesGlobales.h"

#include "Bibliotheque_header/TypeBoiteSaisie.h"
#include "Bibliotheque_header/OutilsBoiteSaisie.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsZoneTexte.h"
#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsCouleur.h"
#include "Bibliotheque_header/OutilsEvenement.h"

#include "InitialisationJeu.h"
#include "GestionJeu.h"

static Direction direction_actuelle = RIGHT;
static int position_largeur = FENETRE_LARGEUR / 2;
static int position_hauteur = FENETRE_HAUTEUR / 2;
static Uint32 temps_precedent = 0;

void gestion_jeu(SDL_Event event) {
    int touche_appuyee = SP_Gestion_Clavier(event);

    if (touche_appuyee == -1) {
        return;
    }

    switch (touche_appuyee) {
        case UP:
            if (direction_actuelle != DOWN) {
                direction_actuelle = UP;
            }
            break;
        case DOWN:
            if (direction_actuelle != UP) {
                direction_actuelle = DOWN;
            }
            break;
        case LEFT:
            if (direction_actuelle != RIGHT) {
                direction_actuelle = LEFT;
            }
            break;
        case RIGHT:
            if (direction_actuelle != LEFT) {
                direction_actuelle = RIGHT;
            }
            break;
    }
}

void dessiner_tete(void,difficulte) {
    int intervalle = 50;
    int nombre_pas = 1;
    Uint32 temps_actuel = SDL_GetTicks();

    switch (difficulte) {
        case 1:
            intervalle = 50;
            nombre_pas = 1;
            break;
        case 2:
            intervalle = 10;
            nombre_pas = 1;
            break;
        case 3:
            intervalle = 1;
            nombre_pas = 10;//pour rendre le mode hardcore impossible
            break;
    }

    if (temps_precedent == 0) {
        temps_precedent = temps_actuel;
    } else if (temps_actuel - temps_precedent >= (Uint32)intervalle) {
        for (int pas = 0; pas < nombre_pas; pas++) {
            if (direction_actuelle == UP) {
                position_hauteur -= TAILLE_PAS;
            } else if (direction_actuelle == DOWN) {
                position_hauteur += TAILLE_PAS;
            } else if (direction_actuelle == LEFT) {
                position_largeur -= TAILLE_PAS;
            } else {
                position_largeur += TAILLE_PAS;
            }
        }

        temps_precedent = temps_actuel;
    }

    if (direction_actuelle == UP) {
        SP_Dessiner_Texture(TEXTURE_TETE_UP, position_largeur, position_hauteur, TAILLE_CELLULE, TAILLE_CELLULE);
    } else if (direction_actuelle == DOWN) {
        SP_Dessiner_Texture(TEXTURE_TETE_DOWN, position_largeur, position_hauteur, TAILLE_CELLULE, TAILLE_CELLULE);
    } else if (direction_actuelle == LEFT) {
        SP_Dessiner_Texture(TEXTURE_TETE_LEFT, position_largeur, position_hauteur, TAILLE_CELLULE, TAILLE_CELLULE);
    } else {
        SP_Dessiner_Texture(TEXTURE_TETE_RIGHT, position_largeur, position_hauteur, TAILLE_CELLULE, TAILLE_CELLULE);
    }
}
