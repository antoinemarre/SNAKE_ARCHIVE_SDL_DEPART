
//==================================================================================
//==================================================================================
// Exemple de Programme utilisant la librairie SDL3
// Ne pas h�siter � utiliser ChatGPT pour des exemples de Code
// Attention car les exemples sont souvent donn�s avec SDL2 qui est obsol�te
// Les adaptations necessaires sont parfois guid�s par le compilateur donc
// bien regarger les messages de compilation
//==================================================================================
//==================================================================================

//==================================================================================
//==================================================================================
// Inclusion des biblioth�ques
//==================================================================================
//==================================================================================

// Inclusion des biblioth�ques C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#endif

// Inclusion des biblioth�ques SDL3

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

// Inclusion fichiers de d�clarations de variables et de types

#include "ConfigurationJeu.h"
#include "MesTypes.h"
#include "VariablesGlobales.h"

// Inclusion des biblioth�ques d'outils

#include "Bibliotheque_header/Initialisation_SDL.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsEvenement.h"
#include "Bibliotheque_header/OutilsCouleur.h"

// Inclusion des sous-programmes personnels

#include "InitialisationJeu.h"
#include "GestionMenuAccueil.h"
#include "GestionMenuParametrage.h"
#include "GestionJeu.h"
#include "GestionSons.h"
#include "GestionSkin.h"
#include "GestionGraphismes.h"
#include "InitialisationTexture.h"

//==================================================================================
//==================================================================================
// Programme Principal
//==================================================================================
//==================================================================================

int main(int argc, char *argv[]) {

    int etatMenu    = MENU_ACCEUIL      ;

#ifdef _WIN32
    char* repertoireExe = SDL_GetBasePath();
    if (repertoireExe != NULL) {
        _chdir(repertoireExe);
        SDL_free(repertoireExe);
    }
#endif

    //==================================================================================
    // Appel � l'initialisation du jeu
    // ==> a appeler obligatoirement au d�but d'un code utilisant la SDL3
    // Contient �galement des instructions pour charges des images de son choix
    // Voir dans "InitialisationJeu.c"
    //==================================================================================

    SP_Initialisation_SDL() ;
    SP_Initialisation_Textures();
    SP_Structure_Menu_Accueil();
    SP_Structure_Menu_Parametrage();

    while (etatMenu != QUITTER_MENU)
    {

    SDL_Event e;

        while ( SP_surveillance_Evenement(&e) !=0  )
        {
                if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
                    !SDL_ConvertEventToRenderCoordinates(renderer, &e)) {
                    printf("Erreur de conversion du clic : %s\n", SDL_GetError());
                }

                if (etatMenu == MENU_ACCEUIL) {
                    SP_Gestion_Evenements_Menu_Accueil(e, &etatMenu);
                } else if (etatMenu == MENU_PARAMETRAGE) {
                    SP_Gestion_Evenements_Menu_Parametrage(e, &etatMenu);
                } else if (etatMenu == MENU_JEU) {
                    gestion_jeu(e, &etatMenu);
                } else if (etatMenu == MENU_SKIN) {
                    SP_Gestion_Evenements_Menu_Skin(e, &etatMenu);
                } else if (etatMenu == MENU_GAME_OVER) {
                    SP_Gestion_Evenements_Game_Over(e, &etatMenu);
                 }

        }
        SP_Mettre_A_Jour_Jeu(NIVEAU_JEU, &etatMenu);
        SP_Nettoyer_Ecran(NOIR) ;

        SP_Gestion_Graphismes(&etatMenu);

        Mise_A_jour_Fenetre() ;

        SDL_Delay(16); // ~60 FPS
    }

    SP_Fermer_Sons();
    SP_Quitter_SDL();

    return 0;
}
