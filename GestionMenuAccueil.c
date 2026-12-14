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

void SP_Structure_Menu_Accueil()
{
    float largeurBouton = FENETRE_LARGEUR / 2;
    float xBouton = (FENETRE_LARGEUR - largeurBouton) / 2;
    float yBouton = FENETRE_HAUTEUR / 2 - 170;

    SP_Creation_Bouton(ListeBouton_Menu_Accueil, "arial_bold", 48, xBouton, yBouton, largeurBouton, 70, "JOUER", BLANC, BLANC);
    SP_Creation_Bouton(ListeBouton_Menu_Accueil + 1, "arial_bold", 48, xBouton, yBouton + 85, largeurBouton, 70, "SKIN", BLANC, BLANC);
    SP_Creation_Bouton(ListeBouton_Menu_Accueil + 2, "arial_bold", 48, xBouton, yBouton + 170, largeurBouton, 70, "PARAMETRES", BLANC, BLANC);
    SP_Creation_Bouton(ListeBouton_Menu_Accueil + 3, "arial_bold", 48, xBouton, yBouton + 255, largeurBouton, 70, "QUITTER", BLANC, BLANC);
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
// Gestion des EVENEMENTS
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

void SP_Gestion_Evenements_Menu_Accueil(SDL_Event e, int *p_etatMenu)
{

    // Menu ACCEUIL ==>  / JEU / SKIN / PARAMETRAGE / QUITTER /

    int flag = SP_Surveillance_Bouton(e, ListeBouton_Menu_Accueil, 4);

    if (flag == 0)
    {

        // printf("Tu viens d'appuyer sur Jouer \n") ;
        SP_Demarrer_Nouvelle_Partie();
        *p_etatMenu = MENU_JEU;
    }

    else if (flag == 1)
    {

        // printf("Tu viens d'appuyer sur Skin \n") ;
        *p_etatMenu = MENU_SKIN;
    }

    else if (flag == 2)
    {

        // printf ("Tu viens d'appuyer sur Parametres \n");
        *p_etatMenu = MENU_PARAMETRAGE;
    }
    else if (flag == 3)
    {

        // printf ("Tu viens d'appuyer sur Quitter \n");
        *p_etatMenu = QUITTER_MENU;
    }
}
