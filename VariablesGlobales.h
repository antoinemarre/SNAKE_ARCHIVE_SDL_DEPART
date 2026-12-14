#ifndef COULEURS_H_INCLUDED
#define COULEURS_H_INCLUDED

#include "MesTypes.h"
#include "Bibliotheque_header/TypeBoiteSaisie.h"
#include "Bibliotheque_header/TypeBouton.h"
#include "Bibliotheque_header/TypeZoneTexte.h"

//===============================================================
// Déclaration des Fenetres necessaires à l'application
//==============================================================*/

extern SDL_Window*      window                         ;
extern SDL_Renderer*    renderer                       ;

//===============================================================
// Déclaration des Boutons utilisés
//==============================================================*/

extern type_Bouton ListeBouton_Menu_Accueil[4] ;

//===============================================================
// Déclaration des zones de texte utilisées
//==============================================================*/

extern type_ZoneTexte texteAccueil           ;

//===============================================================
// Déclaration des textures utilisées
//==============================================================*/

extern SDL_Texture*     TEXTURE_FOND_ACCEUIL            ;

extern SDL_Texture*     TEXTURE_FOND_PARTIE             ;
extern SDL_Texture*     TEXTURE_TETE_UP                ;
extern SDL_Texture*     TEXTURE_TETE_DOWN              ;
extern SDL_Texture*     TEXTURE_TETE_LEFT              ;
extern SDL_Texture*     TEXTURE_BORD_ARENE              ;
extern SDL_Texture*     TEXTURE_FOND_ARENE               ;
extern SDL_Texture*     TEXTURE_TETE_RIGHT              ;
extern SDL_Texture*     TEXTURE_CORPS_SERPENT            ;
extern SDL_Texture*     TEXTURE_FOND_JEU            ;
extern SDL_Texture*     TEXTURE_FOND_PARAMETRAGE            ;

extern int NIVEAU_JEU;
extern int taille_corps;
extern int NUMERO_SON_POMME;
extern int NUMERO_SON_GEMME;
extern int EASTER_EGG_ACTIF;

#endif // COULEURS_H_INCLUDED
