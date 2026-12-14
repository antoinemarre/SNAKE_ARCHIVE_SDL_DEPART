#include <SDL3/SDL.h>

#include "MesTypes.h"
#include "Bibliotheque_header/TypeBoiteSaisie.h"
#include "Bibliotheque_header/TypeBouton.h"
#include "Bibliotheque_header/TypeZoneTexte.h"

//===============================================================
// Déclaration des Fenetres necessaires à l'application
//==============================================================*/

SDL_Window*      window                         ;
SDL_Renderer*    renderer                       ;

//===============================================================
// Déclaration des Boutons utilisés
//==============================================================*/

type_Bouton ListeBouton_Menu_Accueil[4] ;

//===============================================================
// Déclaration des zones de texte utilisés
//==============================================================*/

type_ZoneTexte texteAccueil ;

//===============================================================
// Déclaration des textures utilisées
//==============================================================*/

SDL_Texture*     TEXTURE_FOND_ACCEUIL            ;
SDL_Texture*     TEXTURE_FOND_PARTIE             ;
SDL_Texture*     TEXTURE_TETE_UP                ;
SDL_Texture*     TEXTURE_TETE_DOWN              ;
SDL_Texture*     TEXTURE_TETE_LEFT              ;
SDL_Texture*     TEXTURE_FOND_ARENE              ;
SDL_Texture*     TEXTURE_BORD_ARENE              ;
SDL_Texture*     TEXTURE_TETE_RIGHT              ;
SDL_Texture*     TEXTURE_CORPS_SERPENT            ;
SDL_Texture*     TEXTURE_FOND_JEU                ;
SDL_Texture*     TEXTURE_FOND_PARAMETRAGE        ;

int NIVEAU_JEU = DIFFICULTE_INTERMEDIAIRE;
int taille_corps =2;
int NUMERO_SON_POMME = 1;
int NUMERO_SON_GEMME = 1;
int EASTER_EGG_ACTIF = 0;
