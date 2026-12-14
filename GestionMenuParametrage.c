#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>


#include "MesTypes.h"
#include "VariablesGlobales.h"
#include "ConfigurationJeu.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsZoneTexte.h"
#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsCouleur.h"

#include "GestionJeu.h"
#include "InitialisationJeu.h"

//////////////////////////////////////////////////////////////////////////////////
// Gestion des EVENEMENTS du menu
//////////////////////////////////////////////////////////////////////////////////

static type_Bouton boutonRetourParametrage;

void SP_Structure_Menu_Parametrage(void) {
    SP_Creation_Bouton(&boutonRetourParametrage, "arial_bold", 20,
                       FENETRE_LARGEUR - 160.0f, 20.0f,
                       140.0f, 40.0f, "RETOUR", BLANC, BLEU_CLAIR);
}

void SP_Dessiner_Menu_Parametrage(void) {
    SP_Dessiner_Texture(TEXTURE_FOND_PARAMETRAGE, 0, 0,
                        FENETRE_LARGEUR, FENETRE_HAUTEUR);
    SP_Dessiner_Bouton(boutonRetourParametrage);
}

void SP_Gestion_Evenements_Menu_Parametrage(SDL_Event evenement, int* etatMenu) {
    if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.key == SDLK_ESCAPE) {
        *etatMenu = MENU_ACCEUIL;
    } else if (SP_Surveillance_Bouton(evenement, &boutonRetourParametrage, 1) == 0) {
        *etatMenu = MENU_ACCEUIL;
    }
}


//////////////////////////////////////////////////////////////////////////////////
// Gestion de la structure du menu
//////////////////////////////////////////////////////////////////////////////////



