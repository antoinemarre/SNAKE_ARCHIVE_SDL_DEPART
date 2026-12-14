#include <SDL3/SDL.h>
#include <stdio.h>

#include "MesTypes.h"
#include "VariablesGlobales.h"
#include "ConfigurationJeu.h"
#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsCouleur.h"
#include "GestionJeu.h"

static type_Bouton boutonsDifficulte[3];
static int maximumSons[2];
static int sonsMenuInitialise = 0;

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
    SDL_FRect boutonGauche = {410.0f, (float)y, 40.0f, 40.0f};
    SDL_FRect boutonDroite = {530.0f, (float)y, 40.0f, 40.0f};
    int numero = type == 0 ? NUMERO_SON_POMME : NUMERO_SON_GEMME;
    char choix[32];

    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
    SDL_RenderRect(renderer, &boutonGauche);
    SDL_RenderRect(renderer, &boutonDroite);
    SDL_RenderDebugText(renderer, 426.0f, (float)y + 15.0f, "<");
    SDL_RenderDebugText(renderer, 546.0f, (float)y + 15.0f, ">");
    SDL_RenderDebugText(renderer, 170.0f, (float)y + 15.0f, titre);

    if (maximumSons[type] == 0) {
        snprintf(choix, sizeof(choix), "aucun son");
    } else {
        snprintf(choix, sizeof(choix), "%d / %d", numero, maximumSons[type]);
    }
    SDL_RenderDebugText(renderer, 465.0f, (float)y + 15.0f, choix);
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
}

void SP_Dessiner_Menu_Parametrage(void) {
    SP_Initialiser_Choix_Sons();
    SP_Dessiner_Texture(TEXTURE_FOND_PARAMETRAGE, 0, 0,
                        FENETRE_LARGEUR, FENETRE_HAUTEUR);

    for (int i = 0; i < 3; i++) {
        boutonsDifficulte[i].backGroundColor = (i == NIVEAU_JEU)
            ? (SDL_Color){255, 230, 150, 255}
            : BLANC;
        SP_Dessiner_Bouton(boutonsDifficulte[i]);
    }

    SP_Dessiner_Choix_Son("SON POMME", 0, 700);
    SP_Dessiner_Choix_Son("SON GEMME", 1, 770);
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

    if (evenement.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        int x = (int)evenement.button.x;
        int y = (int)evenement.button.y;

        if (x >= 410 && x <= 450 && y >= 700 && y <= 740) {
            SP_Choisir_Son(0, -1);
        } else if (x >= 530 && x <= 570 && y >= 700 && y <= 740) {
            SP_Choisir_Son(0, 1);
        } else if (x >= 410 && x <= 450 && y >= 770 && y <= 810) {
            SP_Choisir_Son(1, -1);
        } else if (x >= 530 && x <= 570 && y >= 770 && y <= 810) {
            SP_Choisir_Son(1, 1);
        }
    }

}
