#include <SDL3/SDL.h>
#include "../MesTypes.h"

/*=======================================================================
     SP de gestion du clavier
     Surveille l'activité du clavier. Quand un évènement SDL_EVENT_KEY_DOWN
     est détecté ( Appuie sur une touche ) , on cherche quel touche est
     sollicitée parmi {UP, DOWN, LEFT, RIGHT}. On a choisit ici le code
     suivant pour chaque touche :

     UP = 0 / DOWN = 1 / LEFT = 2 / RIGHT = 3

     Les test des directions utilisent :

     enum {UP, DOWN, LEFT, RIGHT} ; ( dans MesTypes.h )

     Cela permet de manipuler les labels UP, DOWN, LEFT, RIGHT au lieu des
     {0,1,2,3}. L'écriture du code est alors facilitée

     Le SP retourne donc le code de la touche qui vient d'être appuyée.
     S'il n'y a pas d'appuie, le SP renvoie -1

========================================================================*/

int SP_Gestion_Clavier(SDL_Event event) {

int touche = -1  ;

    if ( event.type == SDL_EVENT_KEY_DOWN ) {

      switch (event.key.key)  {

       case SDLK_UP:       touche = UP ; break;

       case SDLK_DOWN:     touche = DOWN ; break;

       case SDLK_LEFT:     touche = LEFT ;  break;

       case SDLK_RIGHT:    touche = RIGHT ;  break;


    }

}

return(touche) ;

}

int SP_surveillance_Evenement(SDL_Event* e) {

int flag_Evenement ;

flag_Evenement = SDL_PollEvent(e)  ;

return(flag_Evenement) ;

}

