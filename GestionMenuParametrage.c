#include <SDL3/SDL.h>

#include "MesTypes.h"
#include "VariablesGlobales.h"
#include "ConfigurationJeu.h"
#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsCouleur.h"
#include "GestionJeu.h"

static type_Bouton boutonsDifficulte[3];
static type_Bouton boutonsDaltonien[2];

void SP_Structure_Menu_Parametrage(void) {
    float largeur = 210.0f;
    float espace = 35.0f;
    float debutX = (FENETRE_LARGEUR - (3 * largeur + 2 * espace)) / 2;
    float y = FENETRE_HAUTEUR / 2 - 90.0f;

    SP_Creation_Bouton(&boutonsDifficulte[0], "arial_bold", 28,
                       debutX, y, largeur, 70, "Facile", BLANC, NOIR);
    SP_Creation_Bouton(&boutonsDifficulte[1], "arial_bold", 28,
                       debutX + largeur + espace, y, largeur, 70,
                       "Intermédiaire", BLANC, NOIR);
    SP_Creation_Bouton(&boutonsDifficulte[2], "arial_bold", 28,
                       debutX + 2 * (largeur + espace), y, largeur, 70,
                       "Hardcore", BLANC, NOIR);

    float modeX = (FENETRE_LARGEUR - 300.0f) / 2;
    SP_Creation_Bouton(&boutonsDaltonien[0], "arial_bold", 28,
                       modeX, y + 120.0f, 300, 70,
                       "Daltonien : OFF", BLANC, NOIR);
    SP_Creation_Bouton(&boutonsDaltonien[1], "arial_bold", 28,
                       modeX, y + 120.0f, 300, 70,
                       "Daltonien : ON", BLANC, NOIR);
}

static void SP_Dessiner_Bouton_Neon(type_Bouton bouton, SDL_Color couleur) {
    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);
    SDL_RenderRect(renderer, &bouton.rect);
    SDL_RenderTexture(renderer, bouton.textTexture, NULL, &bouton.textRect);
}

void SP_Dessiner_Menu_Parametrage(void) {
    SP_Dessiner_Texture(TEXTURE_FOND_PARAMETRAGE, 0, 0,
                        FENETRE_LARGEUR, FENETRE_HAUTEUR);

    for (int i = 0; i < 3; i++) {
        SDL_Color couleur = (i == NIVEAU_JEU)
            ? (SDL_Color){255, 0, 255, 255}
            : (SDL_Color){0, 255, 255, 255};
        SP_Dessiner_Bouton_Neon(boutonsDifficulte[i], couleur);
    }

    SP_Dessiner_Bouton_Neon(boutonsDaltonien[MODE_DALTONIEN],
                            (SDL_Color){0, 255, 255, 255});
    SP_Dessiner_Bouton_Retour_Menu();
}

void SP_Gestion_Evenements_Menu_Parametrage(SDL_Event evenement, int* etatMenu) {
    if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.key == SDLK_ESCAPE) {
        *etatMenu = MENU_ACCEUIL;
        return;
    }

    SP_Gestion_Evenements_Menu_Jeu(evenement, etatMenu);
    if (*etatMenu != MENU_PARAMETRAGE) {
        return;
    }

    int choix = SP_Surveillance_Bouton(evenement, boutonsDifficulte, 3);
    if (choix >= 0) {
        NIVEAU_JEU = choix;
    }

    if (SP_Surveillance_Bouton(evenement,
                               &boutonsDaltonien[MODE_DALTONIEN], 1) == 0) {
        MODE_DALTONIEN = 1 - MODE_DALTONIEN;
    }
}
