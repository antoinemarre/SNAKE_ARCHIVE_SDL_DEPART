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

// int touche_appuyée = -1;
// void gestion_partie(SDL_Event event) {
//     touche_appuyée = SP_Gestion_Clavier(event);
//     if (touche_appuyée != -1) {
//         switch (touche_appuyée) {
//             case SDLK_UP :

//         }


//     }
// }
static SDL_FRect SP_Rectangle_Bouton_Retour(void) {
    return (SDL_FRect){FENETRE_LARGEUR - 160.0f, 20.0f, 140.0f, 40.0f};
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

void SP_Gestion_Evenements_Menu_Skin(SDL_Event evenement, int* etatMenu) {
    SP_Gestion_Bouton_Retour(evenement, etatMenu);
}





