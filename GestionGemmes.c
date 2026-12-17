#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#include "ConfigurationJeu.h"
#include "VariablesGlobales.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "GestionJeu.h"
#include "GestionGemmes.h"
#include "GestionSons.h"

#define NOMBRE_CASES_JOUABLES ((NOMBRE_CELLULE_LARGEUR - 2) * (NOMBRE_CELLULE_HAUTEUR - 2))

static int gemmeX;
static int gemmeY;
static int gemmeVisible;

int SP_Placer_Gemme(void) {
    int origineX = (FENETRE_LARGEUR - STADE_LARGEUR) / 2;
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;
    int positionsX[NOMBRE_CASES_JOUABLES];
    int positionsY[NOMBRE_CASES_JOUABLES];
    int nombrePositions = 0;

    for (int ligne = 1; ligne < NOMBRE_CELLULE_HAUTEUR - 1; ligne++) {
        for (int colonne = 1; colonne < NOMBRE_CELLULE_LARGEUR - 1; colonne++) {
            int x = origineX + colonne * TAILLE_CELLULE;
            int y = origineY + ligne * TAILLE_CELLULE;
            if (SP_Position_Serpent_Couvre(x, y, TAILLE_CELLULE)) {
                continue;
            }
            positionsX[nombrePositions] = x;
            positionsY[nombrePositions] = y;
            nombrePositions++;
        }
    }

    if (nombrePositions == 0) {
        gemmeVisible = 0;
        return 0;
    }

    int position = rand() % nombrePositions;
    gemmeX = positionsX[position];
    gemmeY = positionsY[position];
    gemmeVisible = 1;
    return 1;
}

void SP_Initialiser_Gemmes(void) {
    if (SP_Obtenir_Texture_Objet(1) == NULL) {
        SP_Definir_Texture_Objet(1, SP_Creation_Texture_Depuis_Image(
            "Gemme_1.png", TAILLE_OBJETS, TAILLE_OBJETS));
    }
}

void SP_Reinitialiser_Gemmes(void) {
    gemmeVisible = 0;
}

int SP_Gerer_Gemme(void) {
    if (!gemmeVisible || !SP_Tete_Proche_Centre_Objet(gemmeX, gemmeY)) {
        return 0;
    }

    SP_Jouer_Son_Gemme();
    gemmeVisible = 0;
    return 200;
}

void SP_Dessiner_Gemme(void) {
    SDL_Texture* textureGemme = SP_Obtenir_Texture_Objet(1);
    int decalageObjet = (TAILLE_OBJETS - TAILLE_CELLULE) / 2;
    if (gemmeVisible && textureGemme != NULL) {
        SP_Dessiner_Texture(textureGemme, gemmeX - decalageObjet,
                            gemmeY - decalageObjet, TAILLE_OBJETS, TAILLE_OBJETS);
    }
}
