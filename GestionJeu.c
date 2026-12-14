#include <math.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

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
#include "InitialisationTexture.h"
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

void dessiner_tete(int difficulte) {
    int intervalle = 50;
    int nombre_pas = 1;
    Uint32 temps_actuel = SDL_GetTicks();

    switch (difficulte) {
        case DIFFICULTE_FACILE:
            intervalle = 50;
            nombre_pas = 1;
            break;
        case DIFFICULTE_INTERMEDIAIRE:
            intervalle = 10;
            nombre_pas = 1;
            break;
        case DIFFICULTE_HARDCORE:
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
static SDL_FRect SP_Rectangle_Bouton_Retour(void) {
    return (SDL_FRect){20.0f, 20.0f, 140.0f, 40.0f};
}

void SP_Dessiner_Bouton_Retour_Menu(void) {
    SDL_FRect bouton = SP_Rectangle_Bouton_Retour();

    SDL_SetRenderDrawColor(renderer, 70, 130, 180, 255);
    SDL_RenderFillRect(renderer, &bouton);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(renderer, bouton.x + 42.0f, bouton.y + 13.0f, "RETOUR");
}

static void SP_Gestion_Bouton_Retour(SDL_Event evenement, int* etatMenu) {
    if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.key == SDLK_ESCAPE) {
        *etatMenu = MENU_ACCEUIL;
    } else if (evenement.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        SDL_FRect bouton = SP_Rectangle_Bouton_Retour();

        if (evenement.button.x >= bouton.x && evenement.button.x <= bouton.x + bouton.w &&
            evenement.button.y >= bouton.y && evenement.button.y <= bouton.y + bouton.h) {
            *etatMenu = MENU_ACCEUIL;
        }
    }
}

void SP_Gestion_Evenements_Menu_Jeu(SDL_Event evenement, int* etatMenu) {
    SP_Gestion_Bouton_Retour(evenement, etatMenu);
}

static const char* nomsSkin[4] = {
    "TETE_LEFT_VERT", "SERPENT", "bord_arene", "jungle"
};
static const char* titresSkin[4] = {
    "TETE", "CORPS", "BORD ARENE", "FOND ARENE"
};
static int numeroSkin[4] = {1, 1, 1, 1};
static SDL_Texture** texturesSkin[4];
static int menuSkinInitialise = 0;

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

    int taille = (element == 3) ? STADE_LARGEUR : TAILLE_CELLULE;
    return SP_Creation_Texture_Depuis_Image(nomImage, taille, taille);
}

static void SP_Initialiser_Menu_Skin(void) {
    if (menuSkinInitialise) {
        return;
    }

    SP_Texture_Arene();
    if (TEXTURE_BORD_ARENE == NULL) {
        TEXTURE_BORD_ARENE = SP_Charger_Skin(2, 1);
    }

    texturesSkin[0] = &TEXTURE_TETE_RIGHT;
    texturesSkin[1] = &TEXTURE_CORPS_SERPENT;
    texturesSkin[2] = &TEXTURE_BORD_ARENE;
    texturesSkin[3] = &TEXTURE_FOND_ARENE;
    menuSkinInitialise = 1;
}

static void SP_Dessiner_Fleche(float x, float y, const char* texte) {
    SDL_FRect bouton = {x, y, 50.0f, 50.0f};
    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
    SDL_RenderRect(renderer, &bouton);
    SDL_RenderDebugText(renderer, x + 20.0f, y + 20.0f, texte);
}

void SP_Dessiner_Menu_Skin(void) {
    SP_Initialiser_Menu_Skin();
    SP_Dessiner_Texture(TEXTURE_FOND_PARAMETRAGE, 0, 0,
                        FENETRE_LARGEUR, FENETRE_HAUTEUR);
    SP_Dessiner_Bouton_Retour_Menu();

    for (int i = 0; i < 4; i++) {
        float y = 130.0f + i * 150.0f;
        SDL_RenderDebugText(renderer, 100.0f, y + 20.0f, titresSkin[i]);
        SP_Dessiner_Fleche(330.0f, y, "<");

        if (*texturesSkin[i] != NULL) {
            SP_Dessiner_Texture(*texturesSkin[i], 400, (int)y,
                                80, 80);
        }

        SP_Dessiner_Fleche(500.0f, y, ">");
        char numero[8];
        snprintf(numero, sizeof(numero), "%d/20", numeroSkin[i]);
        SDL_RenderDebugText(renderer, 570.0f, y + 20.0f, numero);
    }
}

static void SP_Choisir_Skin(int element, int direction) {
    int nouveauNumero = numeroSkin[element] + direction;
    if (nouveauNumero < 1) nouveauNumero = 20;
    if (nouveauNumero > 20) nouveauNumero = 1;

    SDL_Texture* nouvelleTexture = SP_Charger_Skin(element, nouveauNumero);
    if (nouvelleTexture == NULL) {
        return;
    }

    SDL_DestroyTexture(*texturesSkin[element]);
    *texturesSkin[element] = nouvelleTexture;
    numeroSkin[element] = nouveauNumero;
}

void SP_Gestion_Evenements_Menu_Skin(SDL_Event evenement, int* etatMenu) {
    SP_Gestion_Bouton_Retour(evenement, etatMenu);
    if (*etatMenu != MENU_SKIN || evenement.type != SDL_EVENT_MOUSE_BUTTON_DOWN) {
        return;
    }

    SP_Initialiser_Menu_Skin();
    for (int i = 0; i < 4; i++) {
        float y = 130.0f + i * 150.0f;
        if (evenement.button.x >= 330 && evenement.button.x <= 380 &&
            evenement.button.y >= y && evenement.button.y <= y + 50) {
            SP_Choisir_Skin(i, -1);
        } else if (evenement.button.x >= 500 && evenement.button.x <= 550 &&
                   evenement.button.y >= y && evenement.button.y <= y + 50) {
            SP_Choisir_Skin(i, 1);
        }
    }
}



