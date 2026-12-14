#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>

#include "ConfigurationJeu.h"
#include "VariablesGlobales.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "GestionJeu.h"
#include "GestionGemmes.h"
#include "GestionSons.h"

#define NOMBRE_CASES_JOUABLES ((NOMBRE_CELLULE_LARGEUR - 2) * (NOMBRE_CELLULE_HAUTEUR - 2))

static int gemmesDetenues;
static int gemmeX;
static int gemmeY;
static int gemmeVisible;
static int gemmesInitialisees;
static TTF_Font* policeGemmes;

static void SP_Placer_Gemme(int pommeX, int pommeY) {
    int origineX = (FENETRE_LARGEUR - STADE_LARGEUR) / 2;
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;
    int positionsX[NOMBRE_CASES_JOUABLES];
    int positionsY[NOMBRE_CASES_JOUABLES];
    int nombrePositions = 0;

    for (int ligne = 1; ligne < NOMBRE_CELLULE_HAUTEUR - 1; ligne++) {
        for (int colonne = 1; colonne < NOMBRE_CELLULE_LARGEUR - 1; colonne++) {
            int x = origineX + colonne * TAILLE_CELLULE;
            int y = origineY + ligne * TAILLE_CELLULE;
            if (x == pommeX && y == pommeY) {
                continue;
            }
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
        printf("Aucune position libre pour placer la gemme.\n");
        return;
    }

    int position = rand() % nombrePositions;
    gemmeX = positionsX[position];
    gemmeY = positionsY[position];
    gemmeVisible = 1;
}

void SP_Initialiser_Gemmes(void) {
    if (gemmesInitialisees) {
        return;
    }

    FILE* fichier = fopen("gemmes.txt", "r");
    if (fichier != NULL) {
        if (fscanf(fichier, "%d", &gemmesDetenues) != 1) {
            gemmesDetenues = 0;
        }
        fclose(fichier);
    }

    if (SP_Obtenir_Texture_Objet(1) == NULL) {
        SP_Definir_Texture_Objet(1, SP_Creation_Texture_Depuis_Image(
            "Gemme_1.png", TAILLE_OBJETS, TAILLE_OBJETS));
    }
    gemmesInitialisees = 1;
}

void SP_Reinitialiser_Gemmes(void) {
    gemmeVisible = 0;
}

void SP_Notifier_Pomme_Mangee(int pommesMangees, int pommeX, int pommeY) {
    gemmeVisible = 0;
    if (pommesMangees % 10 == 0) {
        SP_Placer_Gemme(pommeX, pommeY);
    }
}

int SP_Gerer_Gemme(void) {
    if (!gemmeVisible || !SP_Tete_Proche_Centre_Objet(gemmeX, gemmeY)) {
        return 0;
    }

    SP_Jouer_Son_Gemme();
    gemmesDetenues++;
    gemmeVisible = 0;

    FILE* fichier = fopen("gemmes.txt", "w");
    if (fichier == NULL) {
        printf("Impossible d'enregistrer le nombre de gemmes.\n");
    } else {
        fprintf(fichier, "%d\n", gemmesDetenues);
        fclose(fichier);
    }
    return 200;
}

static void SP_Dessiner_Texte_Gemmes(const char* texte, float x, float y) {
    if (policeGemmes == NULL) {
        policeGemmes = TTF_OpenFont("polices/arial_bold.ttf", 18);
        if (policeGemmes == NULL) {
            printf("Impossible de charger la police des gemmes : %s\n", SDL_GetError());
            return;
        }
    }

    SDL_Color blanc = {255, 255, 255, 255};
    SDL_Surface* surface = TTF_RenderText_Blended(policeGemmes, texte, 0, blanc);
    if (surface == NULL) {
        printf("Impossible de créer le texte des gemmes : %s\n", SDL_GetError());
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture != NULL) {
        SDL_FRect destination = {x, y, (float)surface->w, (float)surface->h};
        SDL_RenderTexture(renderer, texture, NULL, &destination);
        SDL_DestroyTexture(texture);
    }
    SDL_DestroySurface(surface);
}

void SP_Dessiner_Gemme(void) {
    SDL_Texture* textureGemme = SP_Obtenir_Texture_Objet(1);
    int decalageObjet = (TAILLE_OBJETS - TAILLE_CELLULE) / 2;
    if (gemmeVisible && textureGemme != NULL) {
        SP_Dessiner_Texture(textureGemme, gemmeX - decalageObjet,
                            gemmeY - decalageObjet, TAILLE_OBJETS, TAILLE_OBJETS);
    }

    if (textureGemme != NULL) {
        SP_Dessiner_Texture(textureGemme, FENETRE_LARGEUR / 2 - 25, 8, 24, 24);
    }
    char texte[32];
    snprintf(texte, sizeof(texte), "%d", gemmesDetenues);
    SP_Dessiner_Texte_Gemmes(texte, FENETRE_LARGEUR / 2 + 5, 8);
}
