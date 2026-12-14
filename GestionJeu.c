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
static int jeuDemarre = 0;
static int serpentX = FENETRE_LARGEUR / 2;
static int serpentY = FENETRE_HAUTEUR / 2;
static Uint32 temps_precedent = 0;
static int scoreActuel = 0;
static int meilleurScore = 0;
static int gemmesDetenues = 0;
static int scoreInitialise = 0;
static int pommesMangees = 0;
static int pommeX;
static int pommeY;
static int gemmeX;
static int gemmeY;
static int gemmeVisible = 0;
static SDL_Texture* texturePomme;
static SDL_Texture* textureGemme;
static void SP_Gestion_Bouton_Retour(SDL_Event evenement, int* etatMenu);

static void SP_Placer_Pomme(void) {
    int origineX = (FENETRE_LARGEUR - STADE_LARGEUR) / 2;
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;

    do {
        pommeX = origineX + TAILLE_CELLULE +
                 rand() % (NOMBRE_CELLULE_LARGEUR - 2) * TAILLE_CELLULE;
        pommeY = origineY + TAILLE_CELLULE +
                 rand() % (NOMBRE_CELLULE_HAUTEUR - 2) * TAILLE_CELLULE;
    } while (serpentX < pommeX + TAILLE_CELLULE &&
             serpentX + TAILLE_CELLULE > pommeX &&
             serpentY < pommeY + TAILLE_CELLULE &&
             serpentY + TAILLE_CELLULE > pommeY);
}

static void SP_Placer_Gemme(void) {
    int origineX = (FENETRE_LARGEUR - STADE_LARGEUR) / 2;
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;

    do {
        gemmeX = origineX + TAILLE_CELLULE +
                 rand() % (NOMBRE_CELLULE_LARGEUR - 2) * TAILLE_CELLULE;
        gemmeY = origineY + TAILLE_CELLULE +
                 rand() % (NOMBRE_CELLULE_HAUTEUR - 2) * TAILLE_CELLULE;
    } while ((serpentX < gemmeX + TAILLE_CELLULE &&
              serpentX + TAILLE_CELLULE > gemmeX &&
              serpentY < gemmeY + TAILLE_CELLULE &&
              serpentY + TAILLE_CELLULE > gemmeY) ||
             (pommeX < gemmeX + TAILLE_CELLULE &&
              pommeX + TAILLE_CELLULE > gemmeX &&
              pommeY < gemmeY + TAILLE_CELLULE &&
              pommeY + TAILLE_CELLULE > gemmeY));
}

/* Charge les compteurs sauvegardés et les images une seule fois. */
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

    fichier = fopen("gemmes.txt", "r");
    if (fichier != NULL) {
        if (fscanf(fichier, "%d", &gemmesDetenues) != 1) {
            gemmesDetenues = 0;
        }
        fclose(fichier);
    }

    srand((unsigned int)time(NULL));
    texturePomme = SP_Creation_Texture_Depuis_Image(
        "Pomme.png", TAILLE_OBJETS, TAILLE_OBJETS);
    textureGemme = SP_Creation_Texture_Depuis_Image(
        "Gemme.png", TAILLE_OBJETS, TAILLE_OBJETS);
    SP_Placer_Pomme();
    scoreInitialise = 1;
}

static void SP_Sauvegarder_Gemmes(void) {
    FILE* fichier = fopen("gemmes.txt", "w");
    if (fichier == NULL) {
        printf("Impossible d'enregistrer le nombre de gemmes.\n");
        return;
    }

    fprintf(fichier, "%d\n", gemmesDetenues);
    fclose(fichier);
}

/* Recommence le score et replace la tête au début d'une nouvelle partie. */
void SP_Demarrer_Nouvelle_Partie(void) {
    SP_Initialiser_Score();
    scoreActuel = 0;
    pommesMangees = 0;
    gemmeVisible = 0;
    serpentX = STADE_LARGEUR / 2;
    serpentY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2 + STADE_HAUTEUR / 2;
    direction_actuelle = RIGHT;
    jeuDemarre = 0;
    temps_precedent = 0;
    SP_Placer_Pomme();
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
    if (serpentX < pommeX + TAILLE_CELLULE &&
        serpentX + TAILLE_CELLULE > pommeX &&
        serpentY < pommeY + TAILLE_CELLULE &&
        serpentY + TAILLE_CELLULE > pommeY) {
        SP_Compter_Score(100);
        taille_corps++;
        pommesMangees++;
        gemmeVisible = 0;
        SP_Placer_Pomme();
        if (pommesMangees % 10 == 0) {
            SP_Placer_Gemme();
            gemmeVisible = 1;
        }
    } else if (serpentX < gemmeX + TAILLE_CELLULE &&
               serpentX + TAILLE_CELLULE > gemmeX &&
               serpentY < gemmeY + TAILLE_CELLULE &&
               serpentY + TAILLE_CELLULE > gemmeY &&
               gemmeVisible) {
        SP_Compter_Score(200);
        gemmesDetenues++;
        SP_Sauvegarder_Gemmes();
        gemmeVisible = 0;
    }
}

/* Affiche les objets et les scores à chaque image de la partie. */
static void SP_Dessiner_Score(void) {
    char texte[64];
    int decalage_objet = (TAILLE_OBJETS - TAILLE_CELLULE) / 2;

    if (texturePomme != NULL) {
        SP_Dessiner_Texture(texturePomme, pommeX - decalage_objet,
                            pommeY - decalage_objet, TAILLE_OBJETS, TAILLE_OBJETS);
    }

    if (gemmeVisible && textureGemme != NULL) {
        SP_Dessiner_Texture(textureGemme, gemmeX - decalage_objet,
                            gemmeY - decalage_objet, TAILLE_OBJETS, TAILLE_OBJETS);
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    if (textureGemme != NULL) {
        SP_Dessiner_Texture(textureGemme, FENETRE_LARGEUR / 2 - 25, 8, 24, 24);
    }
    snprintf(texte, sizeof(texte), "%d", gemmesDetenues);
    SDL_RenderDebugText(renderer, FENETRE_LARGEUR / 2 + 5, 16, texte);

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
            if (!jeuDemarre || direction_actuelle != DOWN) {
                direction_actuelle = UP;
            }
            break;
        case DOWN:
            if (!jeuDemarre || direction_actuelle != UP) {
                direction_actuelle = DOWN;
            }
            break;
        case LEFT:
            if (!jeuDemarre || direction_actuelle != RIGHT) {
                direction_actuelle = LEFT;
            }
            break;
        case RIGHT:
            if (!jeuDemarre || direction_actuelle != LEFT) {
                direction_actuelle = RIGHT;
            }
            break;
    }

    if (!jeuDemarre) {
        jeuDemarre = 1;
        temps_precedent = SDL_GetTicks();
    }
}

void dessiner_tete(int difficulte) {
    SP_Initialiser_Score();
    int intervalle = 10;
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
            nombre_pas = 5;//pour rendre le mode hardcore impossible
            break;
    }

    if (!jeuDemarre) {
        temps_precedent = temps_actuel;
    } else if (temps_precedent == 0) {
        temps_precedent = temps_actuel;
    } else if (temps_actuel - temps_precedent >= (Uint32)intervalle) {
        for (int pas = 0; pas < nombre_pas; pas++) {
            if (direction_actuelle == UP) {
                serpentY -= TAILLE_PAS;
            } else if (direction_actuelle == DOWN) {
                serpentY += TAILLE_PAS;
            } else if (direction_actuelle == LEFT) {
                serpentX -= TAILLE_PAS;
            } else {
                serpentX += TAILLE_PAS;
            }
        }

        temps_precedent = temps_actuel;
    }

    SP_Verifier_Collisions_Score();
    SP_Dessiner_Score();

    int decalage_tete = (TAILLE_TETE - TAILLE_CELLULE) / 2;
    if (direction_actuelle == UP) {
        SP_Dessiner_Texture(TEXTURE_TETE_UP, serpentX - decalage_tete,
                            serpentY - decalage_tete, TAILLE_TETE, TAILLE_TETE);
    } else if (direction_actuelle == DOWN) {
        SP_Dessiner_Texture(TEXTURE_TETE_DOWN, serpentX - decalage_tete,
                            serpentY - decalage_tete, TAILLE_TETE, TAILLE_TETE);
    } else if (direction_actuelle == LEFT) {
        SP_Dessiner_Texture(TEXTURE_TETE_LEFT, serpentX - decalage_tete,
                            serpentY - decalage_tete, TAILLE_TETE, TAILLE_TETE);
    } else {
        SP_Dessiner_Texture(TEXTURE_TETE_RIGHT, serpentX - decalage_tete,
                            serpentY - decalage_tete, TAILLE_TETE, TAILLE_TETE);
        for (int i = 0; i < taille_corps; i++) {
            int corpsY = serpentY + (TAILLE_CELLULE - TAILLE_CORPS) / 2;
            for (int j = 0; j < TAILLE_CELLULE; j++) {
                int corpsX = serpentX - decalage_tete -
                             TAILLE_CORPS * (i + 1) - j + TAILLE_CORPS * 3 / 4;
                SP_Dessiner_Texture(TEXTURE_CORPS_SERPENT, corpsX, corpsY, TAILLE_CORPS, TAILLE_CORPS);
            }
        }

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
