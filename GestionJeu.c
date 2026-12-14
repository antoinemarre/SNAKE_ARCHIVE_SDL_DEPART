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
    

}

int touche_appuyée = -1;
void gestion_partie(SDL_Event event) {
    touche_appuyée = SP_Gestion_Clavier(event);
    if (touche_appuyée != -1) {
        switch (touche_appuyée) {
            case SDLK_UP :

        }


    }
}
