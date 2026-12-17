#ifndef MESTYPES_H_INCLUDED
#define MESTYPES_H_INCLUDED


#include <SDL3/SDL.h>

//==================================================
// Valeurs possibles pour l'état des menus
// MENU_ACCEUIL=0 , MENU_PARAMETRAGE = 1, ...
//==================================================

enum {
    MENU_ACCEUIL,
    MENU_PARAMETRAGE,
    MENU_SKIN,
    MENU_COULEUR_STADE,
    MENU_COULEUR_BORD,
    MENU_JEU,
    MENU_GAME_OVER,
    QUITTER_MENU

} ;

//==================================================
// Valeurs possibles pour l'état du Jeu 
// JEU_OFF=0 , JEU_INITIALISATION = 1,...
//==================================================

enum {
    JEU_OFF,
    JEU_INITIALISATION,
    JEU_NOM_JOUEUR,
    JEU_PRET,
    JEU_EN_COURS,
    JEU_TERMINE,


} ;

enum {
    DIFFICULTE_FACILE,
    DIFFICULTE_INTERMEDIAIRE,
    DIFFICULTE_HARDCORE
};

//==================================================
// Valeurs possibles pour les directions clavier
// UP=0 , DOWN = 1, LEFT = 2, RIGHT = 3
//==================================================

typedef enum {UP, DOWN, LEFT, RIGHT} Direction;

//==================================================
// Déclarations des types spécifiques à l'application
//==================================================

typedef struct {

    float x;
    float y;

} type_point;

typedef struct {

 SDL_Texture* motifFond ;
 SDL_Texture* motifBord ;
 SDL_Texture* dessinStade ;

} type_stade ;



#endif // MESTYPES_H_INCLUDED
