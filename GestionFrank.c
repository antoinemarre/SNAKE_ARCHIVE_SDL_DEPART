#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>

#include "ConfigurationJeu.h"
#include "VariablesGlobales.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "GestionFrank.h"
#include "GestionSons.h"

typedef struct {
    float x;
    float y;
    int directionX;
    int directionY;
    float vitesse;
    float taille;
    Uint64 derniereMiseAJour;
    Uint64 debut;
    int visible;
} Frank;

static SDL_Texture* textureFrank;
static Frank frank;
static float prochaineTailleFrank;
static Uint64 prochaineApparitionFrank;
static int avertissementFrankActif;
static Uint64 debutAvertissementFrank;
static TTF_Font* policeAvertissementFrank;
static int chargementPoliceTente;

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

static int SP_Frank_Touche_Tete(float x, float y, float taille,
                                int serpentX, int serpentY) {
    return serpentX < x + taille &&
           serpentX + TAILLE_CELLULE > x &&
           serpentY < y + taille &&
           serpentY + TAILLE_CELLULE > y;
}

static Uint64 SP_Delai_Aleatoire_Frank(void) {
    return DELAI_FRANK_MIN_MS +
           (Uint64)(rand() % (DELAI_FRANK_MAX_MS - DELAI_FRANK_MIN_MS + 1));
}

static float SP_Taille_Maximale_Frank(void) {
    float largeur = (float)(STADE_LARGEUR - 2 * TAILLE_CELLULE);
    float hauteur = (float)(STADE_HAUTEUR - 2 * TAILLE_CELLULE);
    return largeur < hauteur ? largeur : hauteur;
}

static int SP_Placer_Frank(int serpentX, int serpentY) {
    float minimumX = (float)((FENETRE_LARGEUR - STADE_LARGEUR) / 2 +
                             TAILLE_CELLULE);
    float minimumY = (float)((FENETRE_HAUTEUR - STADE_HAUTEUR) / 2 +
                             TAILLE_CELLULE);
    float maximumX = (float)((FENETRE_LARGEUR + STADE_LARGEUR) / 2 -
                             TAILLE_CELLULE) - frank.taille;
    float maximumY = (float)((FENETRE_HAUTEUR + STADE_HAUTEUR) / 2 -
                             TAILLE_CELLULE) - frank.taille;
    if (maximumX < minimumX) {
        maximumX = minimumX;
    }
    if (maximumY < minimumY) {
        maximumY = minimumY;
    }

    int largeurDisponible = (int)(maximumX - minimumX) + 1;
    int hauteurDisponible = (int)(maximumY - minimumY) + 1;
    for (int tentative = 0; tentative < 100; tentative++) {
        frank.x = minimumX + (float)(rand() % largeurDisponible);
        frank.y = minimumY + (float)(rand() % hauteurDisponible);
        if (!SP_Frank_Touche_Tete(
                frank.x, frank.y, frank.taille, serpentX, serpentY)) {
            frank.directionX = (rand() % 2) ? 1 : -1;
            frank.directionY = (rand() % 2) ? 1 : -1;
            frank.visible = 1;
            frank.debut = SDL_GetTicks();
            frank.derniereMiseAJour = frank.debut;
            return 1;
        }
    }
    return 0;
}

static void SP_Mettre_A_Jour_Frank(Uint64 maintenant) {
    float deltaTemps =
        (float)(maintenant - frank.derniereMiseAJour) / 1000.0f;
    if (deltaTemps > 0.1f) {
        deltaTemps = 0.1f;
    }
    frank.derniereMiseAJour = maintenant;

    float minimumX = (float)((FENETRE_LARGEUR - STADE_LARGEUR) / 2 +
                             TAILLE_CELLULE);
    float minimumY = (float)((FENETRE_HAUTEUR - STADE_HAUTEUR) / 2 +
                             TAILLE_CELLULE);
    float maximumX = (float)((FENETRE_LARGEUR + STADE_LARGEUR) / 2 -
                             TAILLE_CELLULE) - frank.taille;
    float maximumY = (float)((FENETRE_HAUTEUR + STADE_HAUTEUR) / 2 -
                             TAILLE_CELLULE) - frank.taille;

    frank.x += frank.directionX * frank.vitesse * deltaTemps;
    while (frank.x < minimumX || frank.x > maximumX) {
        if (frank.x < minimumX) {
            frank.x = minimumX + (minimumX - frank.x);
            frank.directionX = 1;
        } else if (frank.x > maximumX) {
            frank.x = maximumX - (frank.x - maximumX);
            frank.directionX = -1;
        }
    }

    frank.y += frank.directionY * frank.vitesse * deltaTemps;
    while (frank.y < minimumY || frank.y > maximumY) {
        if (frank.y < minimumY) {
            frank.y = minimumY + (minimumY - frank.y);
            frank.directionY = 1;
        } else if (frank.y > maximumY) {
            frank.y = maximumY - (frank.y - maximumY);
            frank.directionY = -1;
        }
    }
}

void SP_Initialiser_Frank(void) {
    if (textureFrank == NULL) {
        textureFrank = SP_Creation_Texture_Depuis_Image(
            "frank.png", TAILLE_FRANK, TAILLE_FRANK);
    }
    frank.visible = 0;
    frank.taille = (float)TAILLE_FRANK;
    frank.vitesse = VITESSE_FRANK;
    prochaineTailleFrank = (float)TAILLE_FRANK;
    prochaineApparitionFrank = 0;
    avertissementFrankActif = 0;
    SP_Arreter_Musique_Frank();
}

void SP_Arreter_Frank(void) {
    frank.visible = 0;
    avertissementFrankActif = 0;
    prochaineApparitionFrank = 0;
    SP_Arreter_Musique_Frank();
}

int SP_Gerer_Frank(int serpentX, int serpentY) {
    Uint64 maintenant = SDL_GetTicks();
    if (!FRANK_ACTIF) {
        SP_Arreter_Frank();
        return FRANK_AUCUN_EVENEMENT;
    }

    if (!frank.visible) {
        if (!avertissementFrankActif) {
            if (prochaineApparitionFrank == 0) {
                prochaineApparitionFrank =
                    maintenant + SP_Delai_Aleatoire_Frank();
            }
            if (maintenant < prochaineApparitionFrank) {
                return FRANK_AUCUN_EVENEMENT;
            }
            avertissementFrankActif = 1;
            debutAvertissementFrank = maintenant;
        }
        if (maintenant - debutAvertissementFrank <
            DUREE_AVERTISSEMENT_FRANK_MS) {
            return FRANK_AUCUN_EVENEMENT;
        }

        avertissementFrankActif = 0;
        float tailleMaximale = SP_Taille_Maximale_Frank();
        float tailleNouvelle = prochaineTailleFrank *
                               FACTEUR_CROISSANCE_FRANK;
        if (tailleNouvelle > tailleMaximale) {
            tailleNouvelle = tailleMaximale;
        }
        frank.taille = tailleNouvelle;
        frank.vitesse = VITESSE_FRANK;
        if (!SP_Placer_Frank(serpentX, serpentY)) {
            frank.taille = prochaineTailleFrank;
            prochaineApparitionFrank =
                maintenant + SP_Delai_Aleatoire_Frank();
            return FRANK_AUCUN_EVENEMENT;
        }
        prochaineTailleFrank = tailleNouvelle;
        SP_Jouer_Musique_Frank();
    }

    if (maintenant - frank.debut >= DUREE_FRANK_MS) {
        frank.visible = 0;
        SP_Arreter_Musique_Frank();
        prochaineApparitionFrank =
            maintenant + SP_Delai_Aleatoire_Frank();
        return FRANK_VAINCU;
    }

    SP_Mettre_A_Jour_Frank(maintenant);
    if (maintenant - frank.debut >= DELAI_PROTECTION_FRANK_MS &&
        SP_Frank_Touche_Tete(
            frank.x, frank.y, frank.taille, serpentX, serpentY)) {
        frank.visible = 0;
        SP_Arreter_Musique_Frank();
        return FRANK_COLLISION;
    }

    return FRANK_AUCUN_EVENEMENT;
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
            "ATTENTION FRANCK ARRIVE, NE LE TOUCHE PAS !",
            positionY, (SDL_Color){255, 230, 150, 255});
        SP_Dessiner_Texte_Avertissement(
            texteCompte, positionY + 30, (SDL_Color){255, 255, 255, 255});
    }

    if (frank.visible && textureFrank != NULL) {
        SP_Dessiner_Texture(textureFrank, (int)frank.x, (int)frank.y,
                            (int)frank.taille, (int)frank.taille);
    }
}
