#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "ConfigurationJeu.h"
#include "MesTypes.h"
#include "VariablesGlobales.h"

#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsEvenement.h"

#include "GestionJeu.h"

static Direction direction_actuelle = RIGHT;
static int position_largeur = FENETRE_LARGEUR / 2;
static int position_hauteur = FENETRE_HAUTEUR / 2;
static Uint32 temps_precedent = 0;
static int scoreActuel = 0;
static int meilleurScore = 0;
static int scoreInitialise = 0;
static int pommeX;
static int pommeY;
static int gemmeX;
static int gemmeY;
static SDL_Texture* texturePomme;
static void SP_Gestion_Bouton_Retour(SDL_Event evenement, int* etatMenu);

/* Place la pomme et la gemme sur des cases libres de l'arène. */
static void SP_Placer_Objets(void) {
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;

    do {
        pommeX = TAILLE_CELLULE + rand() % (NOMBRE_CELLULE_LARGEUR - 2) * TAILLE_CELLULE;
        pommeY = origineY + TAILLE_CELLULE +
                 rand() % (NOMBRE_CELLULE_HAUTEUR - 2) * TAILLE_CELLULE;
    } while (position_largeur < pommeX + TAILLE_CELLULE &&
             position_largeur + TAILLE_CELLULE > pommeX &&
             position_hauteur < pommeY + TAILLE_CELLULE &&
             position_hauteur + TAILLE_CELLULE > pommeY);

    do {
        gemmeX = TAILLE_CELLULE + rand() % (NOMBRE_CELLULE_LARGEUR - 2) * TAILLE_CELLULE;
        gemmeY = origineY + TAILLE_CELLULE +
                 rand() % (NOMBRE_CELLULE_HAUTEUR - 2) * TAILLE_CELLULE;
    } while ((position_largeur < gemmeX + TAILLE_CELLULE &&
              position_largeur + TAILLE_CELLULE > gemmeX &&
              position_hauteur < gemmeY + TAILLE_CELLULE &&
              position_hauteur + TAILLE_CELLULE > gemmeY) ||
             (pommeX == gemmeX && pommeY == gemmeY));
}

/* Charge le record sauvegardé et l'image de la pomme une seule fois. */
static void SP_Initialiser_Score(void) {
    if (scoreInitialise) {
        return;
    }

    FILE* fichier = fopen("meilleur_score.txt", "r");
    if (fichier != NULL) {
        if (fscanf(fichier, "%d", &meilleurScore) != 1) {
            meilleurScore = 0;
        }
        fclose(fichier);
    }

    srand((unsigned int)time(NULL));
    texturePomme = SP_Creation_Texture_Depuis_Image(
        "Pomme_1.png", TAILLE_CELLULE, TAILLE_CELLULE);
    SP_Placer_Objets();
    scoreInitialise = 1;
}

/* Recommence le score et replace la tête au début d'une nouvelle partie. */
void SP_Demarrer_Nouvelle_Partie(void) {
    SP_Initialiser_Score();
    scoreActuel = 0;
    position_largeur = STADE_LARGEUR / 2;
    position_hauteur = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2 + STADE_HAUTEUR / 2;
    direction_actuelle = RIGHT;
    temps_precedent = 0;
    SP_Placer_Objets();
}

/* Ajoute les points et sauvegarde le record quand il est dépassé. */
static void SP_Compter_Score(int points) {
    scoreActuel += points;

    if (scoreActuel > meilleurScore) {
        meilleurScore = scoreActuel;
        FILE* fichier = fopen("meilleur_score.txt", "w");
        if (fichier == NULL) {
            printf("Impossible d'enregistrer le meilleur score.\n");
            return;
        }
        fprintf(fichier, "%d\n", meilleurScore);
        fclose(fichier);
    }
}

/* Donne les points quand la tête touche la pomme ou la gemme. */
static void SP_Verifier_Collisions_Score(void) {
    if (position_largeur < pommeX + TAILLE_CELLULE &&
        position_largeur + TAILLE_CELLULE > pommeX &&
        position_hauteur < pommeY + TAILLE_CELLULE &&
        position_hauteur + TAILLE_CELLULE > pommeY) {
        SP_Compter_Score(100);
        SP_Placer_Objets();
    } else if (position_largeur < gemmeX + TAILLE_CELLULE &&
               position_largeur + TAILLE_CELLULE > gemmeX &&
               position_hauteur < gemmeY + TAILLE_CELLULE &&
               position_hauteur + TAILLE_CELLULE > gemmeY) {
        SP_Compter_Score(200);
        SP_Placer_Objets();
    }
}

/* Affiche les objets et les scores à chaque image de la partie. */
static void SP_Dessiner_Score(void) {
    char texte[64];

    if (texturePomme != NULL) {
        SP_Dessiner_Texture(texturePomme, pommeX, pommeY,
                            TAILLE_CELLULE, TAILLE_CELLULE);
    }

    SDL_FRect gemme = {(float)gemmeX + 8, (float)gemmeY + 8, 24, 24};
    SDL_SetRenderDrawColor(renderer, 0, 255, 180, 255);
    SDL_RenderFillRect(renderer, &gemme);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    snprintf(texte, sizeof(texte), "Score : %d", scoreActuel);
    SDL_RenderDebugText(renderer, FENETRE_LARGEUR - 150, 8, texte);
    snprintf(texte, sizeof(texte), "Record : %d", meilleurScore);
    SDL_RenderDebugText(renderer, FENETRE_LARGEUR - 150, 24, texte);
}

void gestion_jeu(SDL_Event event, int* etatMenu) {
    SP_Gestion_Bouton_Retour(event, etatMenu);
    if (*etatMenu != MENU_JEU) {
        return;
    }

    int touche_appuyee = SP_Gestion_Clavier(event);

    if (touche_appuyee == -1) {
        return;
    }

    switch (touche_appuyee) {
        case UP:
            if (direction_actuelle != DOWN) {
                direction_actuelle = UP;
            }
            break;
        case DOWN:
            if (direction_actuelle != UP) {
                direction_actuelle = DOWN;
            }
            break;
        case LEFT:
            if (direction_actuelle != RIGHT) {
                direction_actuelle = LEFT;
            }
            break;
        case RIGHT:
            if (direction_actuelle != LEFT) {
                direction_actuelle = RIGHT;
            }
            break;
    }
}

void dessiner_tete(int difficulte) {
    SP_Initialiser_Score();
    int intervalle = 50;
    int nombre_pas = 1;
    Uint32 temps_actuel = SDL_GetTicks();

    switch (difficulte) {
        case DIFFICULTE_FACILE:
            intervalle = 50;
            nombre_pas = 1;
            break;
        case DIFFICULTE_INTERMEDIAIRE:
            intervalle = 10;
            nombre_pas = 1;
            break;
        case DIFFICULTE_HARDCORE:
            intervalle = 1;
            nombre_pas = 10;//pour rendre le mode hardcore impossible
            break;
    }

    if (temps_precedent == 0) {
        temps_precedent = temps_actuel;
    } else if (temps_actuel - temps_precedent >= (Uint32)intervalle) {
        for (int pas = 0; pas < nombre_pas; pas++) {
            if (direction_actuelle == UP) {
                position_hauteur -= TAILLE_PAS;
            } else if (direction_actuelle == DOWN) {
                position_hauteur += TAILLE_PAS;
            } else if (direction_actuelle == LEFT) {
                position_largeur -= TAILLE_PAS;
            } else {
                position_largeur += TAILLE_PAS;
            }
        }

        temps_precedent = temps_actuel;
    }

    SP_Verifier_Collisions_Score();
    SP_Dessiner_Score();

    if (direction_actuelle == UP) {
        SP_Dessiner_Texture(TEXTURE_TETE_UP, position_largeur, position_hauteur, TAILLE_CELLULE, TAILLE_CELLULE);
    } else if (direction_actuelle == DOWN) {
        SP_Dessiner_Texture(TEXTURE_TETE_DOWN, position_largeur, position_hauteur, TAILLE_CELLULE, TAILLE_CELLULE);
    } else if (direction_actuelle == LEFT) {
        SP_Dessiner_Texture(TEXTURE_TETE_LEFT, position_largeur, position_hauteur, TAILLE_CELLULE, TAILLE_CELLULE);
    } else {
        SP_Dessiner_Texture(TEXTURE_TETE_RIGHT, position_largeur, position_hauteur, TAILLE_CELLULE, TAILLE_CELLULE);
    }
}
static SDL_FRect SP_Rectangle_Bouton_Retour(void) {
    return (SDL_FRect){20.0f, 20.0f, 140.0f, 40.0f};
}

void SP_Dessiner_Bouton_Retour_Menu(void) {
    SDL_FRect bouton = SP_Rectangle_Bouton_Retour();

    SDL_SetRenderDrawColor(renderer, 70, 130, 180, 255);
    SDL_RenderFillRect(renderer, &bouton);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(renderer, bouton.x + 42.0f, bouton.y + 13.0f, "RETOUR");
}

static void SP_Gestion_Bouton_Retour(SDL_Event evenement, int* etatMenu) {
    if (evenement.type == SDL_EVENT_KEY_DOWN && evenement.key.key == SDLK_ESCAPE) {
        *etatMenu = MENU_ACCEUIL;
    } else if (evenement.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        SDL_FRect bouton = SP_Rectangle_Bouton_Retour();

        if (evenement.button.x >= bouton.x && evenement.button.x <= bouton.x + bouton.w &&
            evenement.button.y >= bouton.y && evenement.button.y <= bouton.y + bouton.h) {
            *etatMenu = MENU_ACCEUIL;
        }
    }
}

void SP_Gestion_Evenements_Menu_Jeu(SDL_Event evenement, int* etatMenu) {
    SP_Gestion_Bouton_Retour(evenement, etatMenu);
}
