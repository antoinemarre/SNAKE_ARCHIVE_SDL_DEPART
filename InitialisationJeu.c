
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>
#include <stdio.h>

#include "ConfigurationJeu.h"
#include "MesTypes.h"
#include "VariablesGlobales.h"

#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsBoiteSaisie.h"
#include "Bibliotheque_header/OutilsCouleur.h"
#include "Bibliotheque_header/OutilsZoneTexte.h"
#include "InitialisationJeu.h"
#include "InitialisationTexture.h"


void affichage_partie(void){
    SP_Dessiner_Texture(TEXTURE_FOND_PARTIE, 0, 0, FENETRE_LARGEUR, FENETRE_HAUTEUR);
    SP_Dessiner_Texture(TEXTURE_TETE_RIGHT, 0, 0, TAILLE_CELLULE, TAILLE_CELLULE);
}


