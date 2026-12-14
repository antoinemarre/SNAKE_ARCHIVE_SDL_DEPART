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

void SP_Initialisation_Textures(void)
{

    TEXTURE_FOND_ACCEUIL = SP_Creation_Texture_Depuis_Image("arriere_plan_menu_1.png", FENETRE_LARGEUR, FENETRE_HAUTEUR);
    SP_Texture_partie();
    SP_Texture_Tete_Right();
}

void SP_Texture_partie(void)
{

    TEXTURE_FOND_PARTIE = SP_Creation_Texture_Depuis_Image("fond_partie.png", FENETRE_LARGEUR, FENETRE_HAUTEUR);
}

void SP_Texture_Tete_Right(void)
{

    TEXTURE_TETE_UP = SP_Creation_Texture_Depuis_Image("TETE_UP_1.png",TAILLE_CELLULE,TAILLE_CELLULE) ;
    TEXTURE_TETE_DOWN = SP_Creation_Texture_Depuis_Image("TETE_DOWN_1.png",TAILLE_CELLULE,TAILLE_CELLULE) ;
    TEXTURE_TETE_LEFT = SP_Creation_Texture_Depuis_Image("TETE_LEFT_1.png",TAILLE_CELLULE,TAILLE_CELLULE) ;
    TEXTURE_TETE_RIGHT = SP_Creation_Texture_Depuis_Image("TETE_RIGHT_1.png", TAILLE_CELLULE, TAILLE_CELLULE);
    TEXTURE_CORPS_SERPENT = SP_Creation_Texture_Depuis_Image("CORPS_1.png", TAILLE_CELLULE, TAILLE_CELLULE);
    TEXTURE_FOND_JEU = SP_Creation_Texture_Depuis_Image("fond_jeu_1.png", FENETRE_LARGEUR, FENETRE_HAUTEUR);
    TEXTURE_FOND_PARAMETRAGE = SP_Creation_Texture_Depuis_Image("arriere_plan_menu_1.png", FENETRE_LARGEUR, FENETRE_HAUTEUR);
}

void SP_Texture_Arene(void)
{
    if (TEXTURE_FOND_ARENE == NULL)
    {
        TEXTURE_FOND_ARENE = SP_Creation_Texture_Depuis_Image("fond_jeu_1.png", STADE_LARGEUR, STADE_HAUTEUR);
    }
}

void SP_Texture_Bord_Arene(void)
{
    if (TEXTURE_BORD_ARENE == NULL)
    {
        TEXTURE_BORD_ARENE = SP_Creation_Texture_Depuis_Image("bord_arene_1.png", TAILLE_CELLULE, TAILLE_CELLULE);
    }
    int origineX = (FENETRE_LARGEUR - STADE_LARGEUR) / 2;
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;

    for (int ligne = 0; ligne < NOMBRE_CELLULE_HAUTEUR; ligne++)
    {
        for (int colonne = 0; colonne < NOMBRE_CELLULE_LARGEUR; colonne++)
        {
            if (ligne == 0 || ligne == NOMBRE_CELLULE_HAUTEUR - 1 ||
                colonne == 0 || colonne == NOMBRE_CELLULE_LARGEUR - 1)
            {
                SP_Dessiner_Texture(TEXTURE_BORD_ARENE,origineX + colonne * TAILLE_CELLULE,origineY + ligne * TAILLE_CELLULE,TAILLE_CELLULE, TAILLE_CELLULE);
            }
        }
    }
}