# Bibliothèque Outils Bouton - [OutilsBoutons.h] <!-- omit in toc -->

Cette bibliothèque permet de créer, dessiner et surveiller des boutons utilisables en SDL3.

## Table des matières <!-- omit in toc -->

- [Types](#types)
  - [`type_bouton`](#type_bouton)
- [Fonctions](#fonctions)
  - [`SP_Creation_Bouton`](#sp_creation_bouton)
  - [`SP_Dessiner_Bouton`](#sp_dessiner_bouton)
  - [`SP_Surveillance_Bouton`](#sp_surveillance_bouton)

## Types 

### `type_bouton`

Structure contenant les paramètrer d'un bouton graphique pour des actions souris

| Champ          | Type               | Description                                      |
|----------------|--------------------|--------------------------------------------------|
| `rect`       | `SDL_FRect`    | Rectangle contenant le bouton                      |
| `label`    | `char*`     | Texte associé au bouton                |
| `textColor` | `SDL_Color`            | Couleur du texte associé au bouton                             |
| `backGroundColor`            | `float`            | Couleur de fond associée au bouton                  |
| `textSurface`            | `SDL_Surface*`     | Surface nécessaire au placement du texte                   |
| `textTexture`            | `SDL_Texture*`            | Texture nécessaire au placement du texte                  |
| `textRect`            | `SDL_FRect`            |  Rectangle contenant le texte du bouton                   |

## Fonctions

### `SP_Creation_Bouton`

**Objectif** : Création d'un bouton d'action pour souris. 

**Prototype :**

```c
void SP_Creation_Bouton (type_Bouton *button, char* nomPolice,float taillePolice,float x,float y,float w,float h,char* text,SDL_Color textColor,SDL_Color backGroundColor)
```

**Arguments :**

| Champ          | Type               | Description                                      |
|----------------|--------------------|--------------------------------------------------|
| `button`       | `type_Bouton *`    | Adresse du Bouton a créer                        |
| `nomPolice`    | `char*`            | Chaine de caractère contenant le nom de la police|
| `taillePolice` | `float`            | Taille de la police.                             |
| `x`            | `float`            | Coordonnée X du coin haut gauche                 |
| `y`            | `float`            | Coordonnée Y du coin haut gauche                 |
| `w`            | `float`            | Largeur du bouton                                |
| `h`            | `float`            | Hauteur du bouton                                |
| `text`         | `char*`            | Chaine de caractère contenue dans le bouton      |
| `textColor`    | `SDL_COLOR`        | Couleur du texte                                 |
| `backGroundColor`   | `SDL_Color`   | Couleur de fond du bouton                        |

### `SP_Dessiner_Bouton`

**Objectif** : Dessine un bouton dans le renderer 

**Prototype :**

```c
void SP_Dessiner_Bouton(type_Bouton button) ; 
```

**Arguments :**

| Champ          | Type               | Description                                         |
|----------------|--------------------|--------------------------------------------------   |
| `button`       | `type_Bouton`      | bouton à dessiner dans le renderer                  |

### `SP_Surveillance_Bouton`

**Objectif** : Détermine quel bouton a été cliqué par l'utilisateur dans une liste de bouton disponible sur le renderer actuel 
Les boutons sont dans une liste [0..nbbouton-1]

**Prototype :**

```c
int SP_Surveillance_Bouton(SDL_Event* e,type_Bouton* boutonToCheck,int nbBouton);
```

**Arguments :**

| Champ          | Type               | Description                                         |
|----------------|--------------------|--------------------------------------------------   |
| `nbBouton`     | `int`              | nombre de bouton dans la liste de boutons à surveiller                |
| `boutonToCheck`    | `type_Bouton*` | Pointeur sur la liste des boutons à surveiller                 |
| `e`    | `SDL_Event`         | Evènement contenant les informations sur les actions réalisées par la souris et la position du pointeur                  |