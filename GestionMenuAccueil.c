#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>
#include <stdio.h>

#include "ConfigurationJeu.h"
#include "VariablesGlobales.h"
#include "MesTypes.h"

#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsZoneTexte.h"
#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsCouleur.h"

#include "GestionJeu.h"
#include "InitialisationJeu.h"

//////////////////////////////////////////////////////////////////////////////////
// CREATION des BOUTONS et des ZONES TEXTE
//////////////////////////////////////////////////////////////////////////////////


void SP_Structure_Menu_Accueil() {

// Création des boutons
SP_Creation_Bouton(ListeBouton_Menu_Accueil,"arial_bold",20,0,TAILLE_CELLULE,4*TAILLE_CELLULE,TAILLE_CELLULE,"JOUER",BLEU_CLAIR,BLANC);
SP_Creation_Bouton(ListeBouton_Menu_Accueil+1,"arial_bold",20,0,2*TAILLE_CELLULE,4*TAILLE_CELLULE,TAILLE_CELLULE,"SKIN",BLEU_CLAIR,BLANC);
SP_Creation_Bouton(ListeBouton_Menu_Accueil+2,"arial_bold",20,0,3*TAILLE_CELLULE,4*TAILLE_CELLULE,TAILLE_CELLULE,"PARAMETRES",BLEU_CLAIR,BLANC);
SP_Creation_Bouton(ListeBouton_Menu_Accueil+3,"arial_bold",20,0,4*TAILLE_CELLULE,4*TAILLE_CELLULE,TAILLE_CELLULE,"QUITTER",BLEU_CLAIR,BLANC);

// Création des zones de texte

SP_Creation_Zone_Texte(&texteAccueil,"arial_bold",20,0,0) ;

}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
// Gestion des EVENEMENTS
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

void SP_Gestion_Evenements_Menu_Accueil( SDL_Event e , int* p_etatMenu ){

// Menu ACCEUIL ==>  / JEU / SKIN / PARAMETRAGE / QUITTER /

int flag = SP_Surveillance_Bouton(e, ListeBouton_Menu_Accueil, 4);

if (flag == 0)  {

    //printf("Tu viens d'appuyer sur Jouer \n") ;
    *p_etatMenu = MENU_JEU ;

}

else if (flag == 1) {

    //printf("Tu viens d'appuyer sur Skin \n") ;
    *p_etatMenu = MENU_SKIN ;
}

else if (flag == 2) {

    //printf ("Tu viens d'appuyer sur Parametres \n");
     *p_etatMenu = MENU_PARAMETRAGE ;

}
else if (flag == 3) {

    //printf ("Tu viens d'appuyer sur Quitter \n");
    *p_etatMenu = QUITTER_MENU ;

}


}
