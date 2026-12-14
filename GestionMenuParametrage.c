#include <SDL3/SDL.h>

#include "MesTypes.h"
#include "VariablesGlobales.h"
#include "ConfigurationJeu.h"
#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsCouleur.h"
#include "GestionJeu.h"

static type_Bouton boutonsDifficulte[3];

void SP_Structure_Menu_Parametrage(void) {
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
    SP_Dessiner_Texture(TEXTURE_FOND_PARAMETRAGE, 0, 0,
                        FENETRE_LARGEUR, FENETRE_HAUTEUR);

    for (int i = 0; i < 3; i++) {
        boutonsDifficulte[i].backGroundColor = (i == NIVEAU_JEU)
            ? (SDL_Color){255, 230, 150, 255}
            : BLANC;
        SP_Dessiner_Bouton(boutonsDifficulte[i]);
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

}
