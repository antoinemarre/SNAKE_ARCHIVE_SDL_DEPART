
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "ConfigurationJeu.h"
#include "VariablesGlobales.h"
#include "InitialisationJeu.h"

#include "Bibliotheque_header/OutilsZoneTexte.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsBoiteSaisie.h"
#include "Bibliotheque_header/OutilsCouleur.h"

#include "GestionMenuParametrage.h"
#include "GestionJeu.h"
#include "GestionGraphismes.h"


//////////////////////////////////////////////////////////////////////////////////
// Gestion des DESSINS DU MENU ACCUEIL
//////////////////////////////////////////////////////////////////////////////////
void SP_Dessiner_Menu_Accueil() {


    // Dessin des textures

    SP_Dessiner_Texture(TEXTURE_FOND_ACCEUIL,0,0,FENETRE_LARGEUR,FENETRE_HAUTEUR);

    // Dessin des boutons

    SP_Dessiner_Bouton(ListeBouton_Menu_Accueil[0]) ;
    SP_Dessiner_Bouton(ListeBouton_Menu_Accueil[1]) ;
    SP_Dessiner_Bouton(ListeBouton_Menu_Accueil[2]) ;
    SP_Dessiner_Bouton(ListeBouton_Menu_Accueil[3]) ;

    // Dessin des zones de texte

    SP_Dessiner_Zone_Texte(texteAccueil,"Bienvenu dans GEM SNAKE",BLANC) ;


}

void SP_Dessiner_Menu_Jeu() {


    // Dessin des textures

    SP_Dessiner_Texture(TEXTURE_FOND_JEU,0,0,FENETRE_LARGEUR,FENETRE_HAUTEUR);

    // Bouton de retour vers le menu

    SP_Dessiner_Bouton_Retour_Menu();


}
void SP_Dessiner_Menu_Skin() {


    // Dessin des textures

    SP_Dessiner_Texture(TEXTURE_FOND_JEU,0,0,FENETRE_LARGEUR,FENETRE_HAUTEUR);

    // Bouton de retour vers le menu

    SP_Dessiner_Bouton_Retour_Menu();


}


//////////////////////////////////////////////////////////////////////////////////
// Gestion des graphismes selon l'tat du menu
//////////////////////////////////////////////////////////////////////////////////

void SP_Gestion_Graphismes (int etatMenu)
{

    if ( etatMenu == MENU_ACCEUIL )
        SP_Dessiner_Menu_Accueil();
    else if ( etatMenu == MENU_PARAMETRAGE )
        SP_Dessiner_Menu_Parametrage();
     else if ( etatMenu == MENU_JEU )
         SP_Dessiner_Menu_Jeu();
     else if ( etatMenu == MENU_SKIN )
        SP_Dessiner_Menu_Skin();


}
