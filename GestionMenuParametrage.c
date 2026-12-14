#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>

#include "MesTypes.h"
#include "VariablesGlobales.h"
#include "ConfigurationJeu.h"
#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsCouleur.h"
#include "GestionJeu.h"

static type_Bouton boutonsDifficulte[3];
static type_Bouton boutonsEasterEgg[3];
static int maximumSons[2];
static int sonsMenuInitialise = 0;
static TTF_Font* policeSons;

static int SP_Son_Existe(int type, int numero) {
    char chemin[80];
    snprintf(chemin, sizeof(chemin), "sons/son_%s_%d.mp3",
             type == 0 ? "pomme" : "gemme", numero);
    FILE* fichier = fopen(chemin, "rb");
    if (fichier == NULL) {
        return 0;
    }

    fclose(fichier);
    return 1;
}

static void SP_Initialiser_Choix_Sons(void) {
    if (sonsMenuInitialise) {
        return;
    }

    for (int type = 0; type < 2; type++) {
        for (int numero = 1; numero <= 99; numero++) {
            if (SP_Son_Existe(type, numero)) {
                maximumSons[type] = numero;
            }
        }
    }

    sonsMenuInitialise = 1;
}

static void SP_Dessiner_Choix_Son(const char* titre, int type, int y) {
    int numero = type == 0 ? NUMERO_SON_POMME : NUMERO_SON_GEMME;
    char choix[32];
    if (maximumSons[type] == 0) {
        snprintf(choix, sizeof(choix), "aucun son");
    } else {
        snprintf(choix, sizeof(choix), "%d sur %d", numero, maximumSons[type]);
    }

    if (policeSons == NULL) {
        policeSons = TTF_OpenFont("polices/arial_bold.ttf", 24);
    }
    if (policeSons == NULL) {
        printf("Police des sons indisponible : %s\n", SDL_GetError());
        return;
    }

    const char* textes[] = {titre, "<", choix, ">"};
    const int positionsX[] = {250, 420, 470, 570};
    SDL_Color blanc = {255, 255, 255, 255};
    for (int i = 0; i < 4; i++) {
        SDL_Surface* surface = TTF_RenderText_Blended(policeSons, textes[i], 0, blanc);
        if (surface == NULL) {
            printf("Texte de sélection des sons indisponible : %s\n", SDL_GetError());
            continue;
        }
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        if (texture != NULL) {
            SDL_FRect destination = {(float)positionsX[i], (float)y + 8.0f,
                                     (float)surface->w, (float)surface->h};
            SDL_RenderTexture(renderer, texture, NULL, &destination);
            SDL_DestroyTexture(texture);
        } else {
            printf("Texture de sélection des sons indisponible : %s\n", SDL_GetError());
        }
        SDL_DestroySurface(surface);
    }
}

static void SP_Choisir_Son(int type, int direction) {
    int maximum = maximumSons[type];
    int numero = type == 0 ? NUMERO_SON_POMME : NUMERO_SON_GEMME;

    for (int i = 0; i < maximum; i++) {
        numero += direction;
        if (numero < 1) {
            numero = maximum;
        } else if (numero > maximum) {
            numero = 1;
        }

        if (SP_Son_Existe(type, numero)) {
            if (type == 0) {
                NUMERO_SON_POMME = numero;
            } else {
                NUMERO_SON_GEMME = numero;
            }
            return;
        }
    }
}

void SP_Structure_Menu_Parametrage(void) {
    SP_Initialiser_Choix_Sons();

    float largeur = 210.0f;
    float hauteur = 70.0f;
    float espace = 25.0f;
    float x = (FENETRE_LARGEUR - largeur) / 2;
    float debutY = (FENETRE_HAUTEUR - (3 * hauteur + 2 * espace)) / 2;

    SP_Creation_Bouton(&boutonsDifficulte[0], "arial_bold", 28,
                       x, debutY, largeur, hauteur, "Facile", NOIR, BLANC);
    SP_Creation_Bouton(&boutonsDifficulte[1], "arial_bold", 28,
                       x, debutY + hauteur + espace, largeur, hauteur,
                       "Intermédiaire", NOIR, BLANC);
    SP_Creation_Bouton(&boutonsDifficulte[2], "arial_bold", 28,
                       x, debutY + 2 * (hauteur + espace), largeur, hauteur,
                       "Hardcore", NOIR, BLANC);

    SP_Creation_Bouton(&boutonsEasterEgg[0], "arial_bold", 22,
                       230, 200, 190, 48, "EASTER EGG", NOIR, BLANC);
    SP_Creation_Bouton(&boutonsEasterEgg[1], "arial_bold", 22,
                       435, 200, 75, 48, "OFF", NOIR, BLANC);
    SP_Creation_Bouton(&boutonsEasterEgg[2], "arial_bold", 22,
                       520, 200, 75, 48, "ON", NOIR, BLANC);
}

void SP_Dessiner_Menu_Parametrage(void) {
    SP_Initialiser_Choix_Sons();

    for (int i = 0; i < 3; i++) {
        boutonsDifficulte[i].backGroundColor = (i == NIVEAU_JEU)
            ? (SDL_Color){255, 230, 150, 255}
            : BLANC;
        SP_Dessiner_Bouton(boutonsDifficulte[i]);
    }

    SP_Dessiner_Choix_Son("SON POMME", 0, 80);
    SP_Dessiner_Choix_Son("SON GEMME", 1, 140);
    boutonsEasterEgg[1].backGroundColor = EASTER_EGG_ACTIF
        ? BLANC : (SDL_Color){255, 230, 150, 255};
    boutonsEasterEgg[2].backGroundColor = EASTER_EGG_ACTIF
        ? (SDL_Color){255, 230, 150, 255} : BLANC;
    for (int i = 0; i < 3; i++) {
        SP_Dessiner_Bouton(boutonsEasterEgg[i]);
    }
    SP_Dessiner_Bouton_Retour_Menu();
}

void SP_Gestion_Evenements_Menu_Parametrage(SDL_Event evenement, int* etatMenu) {
    SP_Gestion_Evenements_Menu_Jeu(evenement, etatMenu);
    if (*etatMenu != MENU_PARAMETRAGE) {
        return;
    }

    int choix = SP_Surveillance_Bouton(evenement, boutonsDifficulte, 3);
    if (choix >= 0) {
        NIVEAU_JEU = choix;
    }
    choix = SP_Surveillance_Bouton(evenement, &boutonsEasterEgg[1], 2);
    if (choix >= 0) {
        EASTER_EGG_ACTIF = choix;
    }

    if (evenement.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        int x = (int)evenement.button.x;
        int y = (int)evenement.button.y;

        if (x >= 410 && x <= 450 && y >= 80 && y <= 120) {
            SP_Choisir_Son(0, -1);
        } else if (x >= 560 && x <= 600 && y >= 80 && y <= 120) {
            SP_Choisir_Son(0, 1);
        } else if (x >= 410 && x <= 450 && y >= 140 && y <= 180) {
            SP_Choisir_Son(1, -1);
        } else if (x >= 560 && x <= 600 && y >= 140 && y <= 180) {
            SP_Choisir_Son(1, 1);
        }
    }

}
