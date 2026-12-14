#include <SDL3/SDL.h>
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
    "TETE", "CORPS", "FOND JEU", "POMME", "GEMME"
};
static int numeroSkin[5] = {1, 1, 1, 2, 2};
static SDL_Texture** texturesSkin[5];
static SDL_Texture* texturesObjet[2];
static int menuSkinInitialise = 0;
static const char* orientationsTete[4] = {
    "TETE_UP", "TETE_DOWN", "TETE_LEFT", "TETE_RIGHT"
};
static SDL_Texture** texturesTete[4] = {
    &TEXTURE_TETE_UP, &TEXTURE_TETE_DOWN,
    &TEXTURE_TETE_LEFT, &TEXTURE_TETE_RIGHT
};

/* Retourne le nombre maximal de variantes pour chaque élément. */
static int SP_Maximum_Skin(int element) {
    return (element < 2) ? 10 : (element == 2 ? 5 : 2);
}

/* Charge l'image correspondant à un élément et un numéro de skin. */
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

/* Charge les quatre orientations de tête avec le même numéro de skin. */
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

/* Prépare les textures qui seront changées par le menu des skins. */
static void SP_Initialiser_Menu_Skin(void) {
    if (menuSkinInitialise) {
        return;
    }

    SP_Texture_Arene();
    if (TEXTURE_BORD_ARENE == NULL) {
        TEXTURE_BORD_ARENE = SP_Creation_Texture_Depuis_Image(
            "bord_arene_1.png", TAILLE_CELLULE, TAILLE_CELLULE);
    }

    texturesSkin[0] = &TEXTURE_TETE_UP;
    texturesSkin[1] = &TEXTURE_CORPS_SERPENT;
    texturesSkin[2] = &TEXTURE_FOND_ARENE;
    texturesObjet[0] = SP_Obtenir_Texture_Objet(0);
    texturesObjet[1] = SP_Obtenir_Texture_Objet(1);
    for (int i = 0; i < 2; i++) {
        if (texturesObjet[i] == NULL) {
            texturesObjet[i] = SP_Charger_Skin(i + 3, 2);
            SP_Definir_Texture_Objet(i, texturesObjet[i]);
        }
    }
    texturesSkin[3] = &texturesObjet[0];
    texturesSkin[4] = &texturesObjet[1];
    menuSkinInitialise = 1;
}

static void SP_Dessiner_Fleche(float x, float y, const char* texte) {
    SDL_FRect bouton = {x, y, 50.0f, 50.0f};
    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
    SDL_RenderRect(renderer, &bouton);
    SDL_RenderDebugText(renderer, x + 20.0f, y + 20.0f, texte);
}

/* Affiche l'aperçu et les choix disponibles pour chaque élément du skin. */
void SP_Dessiner_Menu_Skin(void) {
    SP_Initialiser_Menu_Skin();
    SP_Dessiner_Texture(TEXTURE_FOND_PARAMETRAGE, 0, 0,
                        FENETRE_LARGEUR, FENETRE_HAUTEUR);
    SP_Dessiner_Bouton_Retour_Menu();

    for (int i = 0; i < 5; i++) {
        float y = 90.0f + i * 145.0f;
        SDL_RenderDebugText(renderer, 100.0f, y + 20.0f, titresSkin[i]);
        SP_Dessiner_Fleche(330.0f, y, "<");

        if (*texturesSkin[i] != NULL) {
            SP_Dessiner_Texture(*texturesSkin[i], 400, (int)y, 80, 80);
        }

        SP_Dessiner_Fleche(500.0f, y, ">");
        char numero[8];
        int dernierNumero = SP_Maximum_Skin(i);
        snprintf(numero, sizeof(numero), "%d/%d", numeroSkin[i], dernierNumero);
        SDL_RenderDebugText(renderer, 570.0f, y + 20.0f, numero);
    }
}

/* Passe à la variante précédente ou suivante si son image existe. */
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

/* Gère le retour et les clics sur les flèches du sélecteur de skins. */
void SP_Gestion_Evenements_Menu_Skin(SDL_Event evenement, int* etatMenu) {
    SP_Gestion_Evenements_Menu_Jeu(evenement, etatMenu);
    if (*etatMenu != MENU_SKIN || evenement.type != SDL_EVENT_MOUSE_BUTTON_DOWN) {
        return;
    }

    SP_Initialiser_Menu_Skin();
    for (int i = 0; i < 5; i++) {
        float y = 90.0f + i * 145.0f;
        if (evenement.button.x >= 330 && evenement.button.x <= 380 &&
            evenement.button.y >= y && evenement.button.y <= y + 50) {
            SP_Choisir_Skin(i, -1);
        } else if (evenement.button.x >= 500 && evenement.button.x <= 550 &&
                   evenement.button.y >= y && evenement.button.y <= y + 50) {
            SP_Choisir_Skin(i, 1);
        }
    }
}
