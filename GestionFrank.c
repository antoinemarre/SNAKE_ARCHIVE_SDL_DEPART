#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>

#include "ConfigurationJeu.h"
#include "VariablesGlobales.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "GestionFrank.h"
#include "GestionSons.h"

static SDL_Texture* textureFrank;
static int frankVisible = 0;

static float frankX;
static float frankY;
static int directionFrankX = 1;
static int directionFrankY = 1;
static Uint64 debutFrank = 0;
static Uint64 derniereMiseAJourFrank = 0;
static Uint64 prochaineApparitionFrank = 0;
static int avertissementFrankActif = 0;
static Uint64 debutAvertissementFrank = 0;
static TTF_Font* policeAvertissementFrank;
static int chargementPoliceTente = 0;

static void SP_Dessiner_Texte_Avertissement(const char* texte, int y,
                                            SDL_Color couleur) {
    if (!chargementPoliceTente) {
        chargementPoliceTente = 1;
        policeAvertissementFrank = TTF_OpenFont("polices/arial_bold.ttf", 24);
        if (policeAvertissementFrank == NULL) {
            printf("Police de l'avertissement de Frank indisponible : %s\n",
                   SDL_GetError());
            return;
        }
    }
    if (policeAvertissementFrank == NULL) {
        return;
    }
    SDL_Surface* surface = TTF_RenderText_Blended(
        policeAvertissementFrank, texte, 0, couleur);
    if (surface == NULL) {
        printf("Texte de l'avertissement de Frank indisponible : %s\n",
               SDL_GetError());
        return;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture != NULL) {
        SDL_FRect destination = {
            (FENETRE_LARGEUR - (float)surface->w) / 2.0f,
            (float)y,
            (float)surface->w,
            (float)surface->h
        };
        SDL_RenderTexture(renderer, texture, NULL, &destination);
        SDL_DestroyTexture(texture);
    } else {
        printf("Texture de l'avertissement de Frank indisponible : %s\n",
               SDL_GetError());
    }
    SDL_DestroySurface(surface);
}

static int SP_Frank_Touche_Tete(float x, float y, int serpentX, int serpentY) {
    return serpentX < x + TAILLE_FRANK &&
           serpentX + TAILLE_CELLULE > x &&
           serpentY < y + TAILLE_FRANK &&
           serpentY + TAILLE_CELLULE > y;
}

static Uint64 SP_Delai_Aleatoire_Frank(void) {
    return DELAI_FRANK_MIN_MS +
           rand() % (DELAI_FRANK_MAX_MS - DELAI_FRANK_MIN_MS + 1);
}

static int SP_Placer_Frank(int serpentX, int serpentY) {
    float minimumX = (float)((FENETRE_LARGEUR - STADE_LARGEUR) / 2 + TAILLE_CELLULE);
    float minimumY = (float)((FENETRE_HAUTEUR - STADE_HAUTEUR) / 2 + TAILLE_CELLULE);
    float maximumX = (float)((FENETRE_LARGEUR + STADE_LARGEUR) / 2 -
                             TAILLE_CELLULE - TAILLE_FRANK);
    float maximumY = (float)((FENETRE_HAUTEUR + STADE_HAUTEUR) / 2 -
                             TAILLE_CELLULE - TAILLE_FRANK);
    if (maximumX < minimumX) {
        maximumX = minimumX;
    }
    if (maximumY < minimumY) {
        maximumY = minimumY;
    }
    int largeurDisponible = (int)(maximumX - minimumX) + 1;
    int hauteurDisponible = (int)(maximumY - minimumY) + 1;
    for (int tentative = 0; tentative < 100; tentative++) {
        frankX = minimumX + rand() % largeurDisponible;
        frankY = minimumY + rand() % hauteurDisponible;
        if (!SP_Frank_Touche_Tete(frankX, frankY, serpentX, serpentY)) {
            directionFrankX = (rand() % 2) ? 1 : -1;
            directionFrankY = (rand() % 2) ? 1 : -1;
            return 1;
        }
    }
    return 0;
}

void SP_Initialiser_Frank(void) {
    if (textureFrank == NULL) {
        textureFrank = SP_Creation_Texture_Depuis_Image(
            "frank.png", TAILLE_FRANK, TAILLE_FRANK);
    }
    SP_Arreter_Frank();
}

void SP_Arreter_Frank(void) {
    frankVisible = 0;
    avertissementFrankActif = 0;
    prochaineApparitionFrank = 0;
    SP_Arreter_Musique_Frank();
}

int SP_Gerer_Frank(int pommesMangees, int serpentX, int serpentY) {
    Uint64 maintenant = SDL_GetTicks();
    if (!EASTER_EGG_ACTIF) {
        SP_Arreter_Frank();
        return 0;
    }
    if (pommesMangees < 5) {
        return 0;
    }
    if (!frankVisible) {
        if (!avertissementFrankActif) {
            if (prochaineApparitionFrank == 0) {
                prochaineApparitionFrank = maintenant + SP_Delai_Aleatoire_Frank();
            }
            if (maintenant < prochaineApparitionFrank) {
                return 0;
            }
            avertissementFrankActif = 1;
            debutAvertissementFrank = maintenant;
        }
        if (maintenant - debutAvertissementFrank <
            DUREE_AVERTISSEMENT_FRANK_MS) {
            return 0;
        }
        avertissementFrankActif = 0;
        if (!SP_Placer_Frank(serpentX, serpentY)) {
            prochaineApparitionFrank = maintenant + SP_Delai_Aleatoire_Frank();
            return 0;
        }
        frankVisible = 1;
        debutFrank = maintenant;
        derniereMiseAJourFrank = maintenant;
        SP_Jouer_Musique_Frank();
    }
    if (maintenant - debutFrank >= DUREE_FRANK_MS) {
        frankVisible = 0;
        SP_Arreter_Musique_Frank();
        prochaineApparitionFrank = maintenant + SP_Delai_Aleatoire_Frank();
        return 0;
    }

    float deltaTemps = (float)(maintenant - derniereMiseAJourFrank) / 1000.0f;
    if (deltaTemps > 0.1f) {
        deltaTemps = 0.1f;
    }
    derniereMiseAJourFrank = maintenant;

    float minimumX = (float)((FENETRE_LARGEUR - STADE_LARGEUR) / 2 + TAILLE_CELLULE);
    float minimumY = (float)((FENETRE_HAUTEUR - STADE_HAUTEUR) / 2 + TAILLE_CELLULE);
    float maximumX = (float)((FENETRE_LARGEUR + STADE_LARGEUR) / 2 -
                             TAILLE_CELLULE - TAILLE_FRANK);
    float maximumY = (float)((FENETRE_HAUTEUR + STADE_HAUTEUR) / 2 -
                             TAILLE_CELLULE - TAILLE_FRANK);
    if (maximumX <= minimumX) {
        frankX = minimumX;
        directionFrankX = 0;
    } else {
        frankX += directionFrankX * VITESSE_FRANK * deltaTemps;
        while (frankX < minimumX || frankX > maximumX) {
            if (frankX < minimumX) {
                frankX = minimumX + (minimumX - frankX);
                directionFrankX = 1;
            } else if (frankX > maximumX) {
                frankX = maximumX - (frankX - maximumX);
                directionFrankX = -1;
            }
        }
    }
    if (maximumY <= minimumY) {
        frankY = minimumY;
        directionFrankY = 0;
    } else {
        frankY += directionFrankY * VITESSE_FRANK * deltaTemps;
        while (frankY < minimumY || frankY > maximumY) {
            if (frankY < minimumY) {
                frankY = minimumY + (minimumY - frankY);
                directionFrankY = 1;
            } else if (frankY > maximumY) {
                frankY = maximumY - (frankY - maximumY);
                directionFrankY = -1;
            }
        }
    }

    if (maintenant - debutFrank >= DELAI_PROTECTION_FRANK_MS &&
        SP_Frank_Touche_Tete(frankX, frankY, serpentX, serpentY)) {
        SP_Arreter_Frank();
        return 1;
    }
    return 0;
}

void SP_Dessiner_Frank(void) {
    if (avertissementFrankActif) {
        Uint64 tempsEcoule = SDL_GetTicks() - debutAvertissementFrank;
        int compte = 3 - (int)(tempsEcoule / 1000);
        if (compte < 1) {
            compte = 1;
        }
        char texteCompte[2] = {(char)('0' + compte), '\0'};
        int positionY = FENETRE_HAUTEUR / 2 - 45;
        SP_Dessiner_Texte_Avertissement(
            "ATTENTION FRANK ARRIVE, NE LE TOUCHE PAS !",
            positionY, (SDL_Color){255, 230, 150, 255});
        SP_Dessiner_Texte_Avertissement(
            texteCompte, positionY + 30, (SDL_Color){255, 255, 255, 255});
    }
    if (frankVisible && textureFrank != NULL) {
        SP_Dessiner_Texture(textureFrank, (int)frankX, (int)frankY,
                            TAILLE_FRANK, TAILLE_FRANK);
    }
}
