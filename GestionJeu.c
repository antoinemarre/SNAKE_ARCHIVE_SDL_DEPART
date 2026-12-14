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

void avancer_serpent (int direction) {
    // direction : 0 = haut, 1 = droite, 2 = bas, 3 = gauche
    int touche_appuyée = -1;
    int direction_actuelle = 1; //direction initiale (droite)
    int direction_suivante = 1; 
    void gestion_partie(SDL_Event event) {
        touche_appuyée = SP_Gestion_Clavier(event);
        if (touche_appuyée != -1) {
            switch (touche_appuyée) {
                case SDLK_UP :
                    if (direction_actuelle != 2) { // ne peut pas aller vers le bas si on va vers le haut
                        direction_suivante = 0; // haut
                    }
                    break;
                case SDLK_DOWN :
                    if (direction_actuelle != 0) { // ne peut pas aller vers le haut si on va vers le bas
                        direction_suivante = 2; // bas
                    }
                    break;
                case SDLK_LEFT :
                    if (direction_actuelle != 1) { // ne peut pas aller vers la droite si on va vers la gauche
                        direction_suivante = 3; // gauche
                    }
                    break;
                case SDLK_RIGHT :
                    if (direction_actuelle != 3) { // ne peut pas aller vers la gauche si on va vers la droite
                        direction_suivante = 1; // droite
                    }
                    break;
            }


        }
    }   
}

