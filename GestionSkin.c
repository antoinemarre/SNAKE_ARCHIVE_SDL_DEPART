#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include "ConfigurationJeu.h"
#include "VariablesGlobales.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "GestionJeu.h"
#include "GestionSkin.h"
#include "InitialisationTexture.h"
#include "MesTypes.h"
static const char* nomsSkin[5] = {
    "TETE_UP", "CORPS", "fond_jeu", "Pomme", "Gemme"
};
static const char* titresSkin[5] = {
    "TÊTE", "CORPS", "FOND", "POMME", "GEMME"
};
static int numeroSkin[5] = {1, 1, 1, 1, 1};
static SDL_Texture** texturesSkin[5];
static SDL_Texture* texturesObjet[2];
static int menuSkinInitialise = 0;
static const char* orientationsTete[4] = {
    "TETE_UP", "TETE_DOWN", "TETE_LEFT", "TETE_RIGHT"
};
static SDL_Texture** texturesTete[4] = {&TEXTURE_TETE_UP, &TEXTURE_TETE_DOWN, &TEXTURE_TETE_LEFT, &TEXTURE_TETE_RIGHT};
static TTF_Font* policeSkin;
static int SP_Maximum_Skin(int element) {
    return (element < 2) ? 5 : 3;
}
static SDL_Texture* SP_Charger_Skin(int element, int numero) {
    char nomImage[80];
    char chemin[100];
    snprintf(nomImage, sizeof(nomImage), "%s_%d.png", nomsSkin[element], numero);
    snprintf(chemin, sizeof(chemin), "images/%s", nomImage);
    FILE* fichier = fopen(chemin, "rb");
    if (fichier == NULL && numero == 1) {
        snprintf(nomImage, sizeof(nomImage), "%s.png", nomsSkin[element]);
        snprintf(chemin, sizeof(chemin), "images/%s", nomImage);
        fichier = fopen(chemin, "rb");
    }
    if (fichier == NULL) {
        printf("Image de skin introuvable : %s\n", chemin);
        return NULL;
    }
    fclose(fichier);
    int taille = (element == 2) ? STADE_LARGEUR : TAILLE_CELLULE;
    return SP_Creation_Texture_Depuis_Image(nomImage, taille, taille);
}
static int SP_Charger_Orientations_Tete(int numero, SDL_Texture* nouvellesTextures[4]) {
    for (int i = 0; i < 4; i++) {
        char nomImage[80];
        char chemin[100];
        snprintf(nomImage, sizeof(nomImage), "%s_%d.png", orientationsTete[i], numero);
        snprintf(chemin, sizeof(chemin), "images/%s", nomImage);
        FILE* fichier = fopen(chemin, "rb");
        if (fichier == NULL) {
            printf("Image de skin introuvable : %s\n", chemin);
            for (int j = 0; j < i; j++) {
                SDL_DestroyTexture(nouvellesTextures[j]);
                nouvellesTextures[j] = NULL;
            }
            return 0;
        }
        fclose(fichier);
        nouvellesTextures[i] = SP_Creation_Texture_Depuis_Image(
            nomImage, TAILLE_CELLULE, TAILLE_CELLULE);
        if (nouvellesTextures[i] == NULL) {
            for (int j = 0; j < i; j++) {
                SDL_DestroyTexture(nouvellesTextures[j]);
                nouvellesTextures[j] = NULL;
            }
            return 0;
        }
    }
    return 1;
}
static void SP_Initialiser_Menu_Skin(void) {
    if (menuSkinInitialise) {
        return;
    }
    SP_Texture_Arene();
    if (TEXTURE_BORD_ARENE == NULL) {
        TEXTURE_BORD_ARENE = SP_Creation_Texture_Depuis_Image("bord_arene_1.png", TAILLE_CELLULE, TAILLE_CELLULE);
    }
    texturesSkin[0] = &TEXTURE_TETE_UP;
    texturesSkin[1] = &TEXTURE_CORPS_SERPENT;
    texturesSkin[2] = &TEXTURE_FOND_ARENE;
    texturesObjet[0] = SP_Obtenir_Texture_Objet(0);
    texturesObjet[1] = SP_Obtenir_Texture_Objet(1);
    for (int i = 0; i < 2; i++) {
        if (texturesObjet[i] == NULL) {
            texturesObjet[i] = SP_Charger_Skin(i + 3, 1);
            SP_Definir_Texture_Objet(i, texturesObjet[i]);
        }
    }
    texturesSkin[3] = &texturesObjet[0];
    texturesSkin[4] = &texturesObjet[1];
    menuSkinInitialise = 1;
}
static void SP_Dessiner_Texte_Skin(const char* texte, int x, int y) {
    if (policeSkin == NULL) policeSkin = TTF_OpenFont("polices/arial_bold.ttf", 24);
    if (policeSkin == NULL) { printf("Police Skin indisponible : %s\n", SDL_GetError()); return; }
    SDL_Color blanc = {255, 255, 255, 255};
    SDL_Surface* surface = TTF_RenderText_Blended(policeSkin, texte, 0, blanc);
    if (surface == NULL) { printf("Texte Skin indisponible : %s\n", SDL_GetError()); return; }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture != NULL) {
        SDL_FRect destination = {(float)x, (float)y, (float)surface->w, (float)surface->h};
        SDL_RenderTexture(renderer, texture, NULL, &destination);
        SDL_DestroyTexture(texture);
    } else {
        printf("Texture de texte Skin indisponible : %s\n", SDL_GetError());
    }
    SDL_DestroySurface(surface);
}
void SP_Dessiner_Menu_Skin(void) {
    SP_Initialiser_Menu_Skin();
    SP_Dessiner_Bouton_Retour_Menu();
    int decalageX = FENETRE_LARGEUR / 2 - 325;
    for (int i = 0; i < 5; i++) {
        int y = 110 + i * 130;
        SP_Dessiner_Texte_Skin(titresSkin[i], 130 + decalageX, y + 24);
        SP_Dessiner_Texte_Skin("<", 230 + decalageX, y + 20);
        if (*texturesSkin[i] != NULL) {
            SP_Dessiner_Texture(*texturesSkin[i], 270 + decalageX, y, 80, 80);
        }
        SP_Dessiner_Texte_Skin(">", 360 + decalageX, y + 20);
        char numero[16];
        snprintf(numero, sizeof(numero), "%d sur %d",
                 numeroSkin[i], SP_Maximum_Skin(i));
        SP_Dessiner_Texte_Skin(numero, 405 + decalageX, y + 24);
    }
}
static void SP_Choisir_Skin(int element, int direction) {
    int nouveauNumero = numeroSkin[element] + direction;
    int dernierNumero = SP_Maximum_Skin(element);
    if (nouveauNumero < 1) nouveauNumero = dernierNumero;
    if (nouveauNumero > dernierNumero) nouveauNumero = 1;
    if (element == 0) {
        SDL_Texture* nouvellesTextures[4] = {NULL, NULL, NULL, NULL};
        if (!SP_Charger_Orientations_Tete(nouveauNumero, nouvellesTextures)) {
            return;
        }
        for (int i = 0; i < 4; i++) {
            SDL_DestroyTexture(*texturesTete[i]);
            *texturesTete[i] = nouvellesTextures[i];
        }
        numeroSkin[element] = nouveauNumero;
        return;
    }
    SDL_Texture* nouvelleTexture = SP_Charger_Skin(element, nouveauNumero);
    if (nouvelleTexture == NULL) {
        return;
    }
    if (element >= 3) {
        int objet = element - 3;
        SP_Definir_Texture_Objet(objet, nouvelleTexture);
        texturesObjet[objet] = nouvelleTexture;
        numeroSkin[element] = nouveauNumero;
        return;
    }
    SDL_DestroyTexture(*texturesSkin[element]);
    *texturesSkin[element] = nouvelleTexture;
    numeroSkin[element] = nouveauNumero;
}
void SP_Reinitialiser_Corps_Skin(void) {
    if (!menuSkinInitialise || numeroSkin[1] == 1) {
        return;
    }
    SDL_Texture* textureInitiale = SP_Charger_Skin(1, 1);
    if (textureInitiale == NULL) {
        return;
    }
    SDL_DestroyTexture(*texturesSkin[1]);
    *texturesSkin[1] = textureInitiale;
    numeroSkin[1] = 1;
}
void SP_Gestion_Evenements_Menu_Skin(SDL_Event evenement, int* etatMenu) {
    SP_Gestion_Evenements_Menu_Jeu(evenement, etatMenu);
    if (*etatMenu != MENU_SKIN || evenement.type != SDL_EVENT_MOUSE_BUTTON_DOWN) {
        return;
    }
    SP_Initialiser_Menu_Skin();
    int decalageX = FENETRE_LARGEUR / 2 - 325;
    for (int i = 0; i < 5; i++) {
        int y = 110 + i * 130;
        if (evenement.button.x >= 220 + decalageX && evenement.button.x <= 260 + decalageX &&
            evenement.button.y >= y && evenement.button.y <= y + 80) {
            SP_Choisir_Skin(i, -1);
        } else if (evenement.button.x >= 350 + decalageX && evenement.button.x <= 390 + decalageX &&
                   evenement.button.y >= y && evenement.button.y <= y + 80) {
            SP_Choisir_Skin(i, 1);
        }
    }
}
