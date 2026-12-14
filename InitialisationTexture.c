#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>
#include <stdio.h>

#include "ConfigurationJeu.h"
#include "VariablesGlobales.h"
#include "InitialisationTexture.h"

#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsCouleur.h"

//====================================================================================================
// SP d'initialisation des textures . Ce sous-programme charge une image PNG dans une texture
// qui pourra �tre utilis� � tout moment pour faire de dessin dans le renderer.
// Exemple d'utilisation  :
// TEXTURE_FOND_ACCEUIL        = SP_Creation_Texture_Depuis_Image("jungle.png",FENETRE_HAUTEUR,FENETRE_HAUTEUR);
//====================================================================================================

void SP_Initialisation_Textures(void) {

TEXTURE_FOND_ACCEUIL = SP_Creation_Texture_Depuis_Image("jungle.png",FENETRE_LARGEUR,FENETRE_HAUTEUR) ;
SP_Texture_partie();
SP_Texture_Tete_Right();
}

void SP_Texture_partie(void) {

TEXTURE_FOND_PARTIE = SP_Creation_Texture_Depuis_Image("fond_partie.png",FENETRE_LARGEUR,FENETRE_HAUTEUR) ;
}   

void SP_Texture_Tete_Right(void) {

TEXTURE_TETE_UP = SP_Creation_Texture_Depuis_Image("TETE_UP_VERT.png",TAILLE_CELLULE,TAILLE_CELLULE) ;
TEXTURE_TETE_DOWN = SP_Creation_Texture_Depuis_Image("TETE_DOWN_VERT.png",TAILLE_CELLULE,TAILLE_CELLULE) ;
TEXTURE_TETE_LEFT = SP_Creation_Texture_Depuis_Image("TETE_LEFT_VERT.png",TAILLE_CELLULE,TAILLE_CELLULE) ;
TEXTURE_TETE_RIGHT = SP_Creation_Texture_Depuis_Image("TETE_RIGHT_VERT.png",TAILLE_CELLULE,TAILLE_CELLULE) ;
}