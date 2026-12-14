#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ConfigurationJeu.h"
#include "MesTypes.h"
#include "VariablesGlobales.h"

#include "Bibliotheque_header/OutilsBouton.h"
#include "Bibliotheque_header/OutilsDessin.h"
#include "Bibliotheque_header/OutilsEvenement.h"
#include "Bibliotheque_header/OutilsCouleur.h"

#include "GestionJeu.h"
#include "GestionSkin.h"

#define LONGUEUR_MAX_SERPENT (NOMBRE_CELLULE_LARGEUR * NOMBRE_CELLULE_HAUTEUR * TAILLE_CELLULE / TAILLE_PAS)

static type_Bouton boutonRetour;
static int boutonRetourInitialise = 0;

static Direction direction_actuelle = RIGHT;
static int jeuDemarre = 0;
static int serpentX = FENETRE_LARGEUR / 2;
static int serpentY = FENETRE_HAUTEUR / 2;
static int corpsX[LONGUEUR_MAX_SERPENT];
static int corpsY[LONGUEUR_MAX_SERPENT];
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
static SDL_Texture* textureGameOver;
static MIX_Mixer* mixerSons;
static MIX_Audio* sonPomme;
static MIX_Audio* sonGemme;
static MIX_Audio* sonMort;
static int initialisationSonsTentee = 0;
static int numeroSonPommeCharge = 0;
static int numeroSonGemmeCharge = 0;
static int chargementSonMortTente = 0;
static TTF_Font* policeScore;
static type_Bouton boutonRejouer;
static int boutonRejouerInitialise = 0;
static void SP_Gestion_Bouton_Retour(SDL_Event evenement, int* etatMenu);

static void SP_Initialiser_Sons(void) {
    if (!initialisationSonsTentee) {
        initialisationSonsTentee = 1;
        if (!MIX_Init()) {
            printf("Impossible d'initialiser SDL_mixer : %s\n", SDL_GetError());
            return;
        }

        mixerSons = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
        if (mixerSons == NULL) {
            printf("Impossible de créer le lecteur audio : %s\n", SDL_GetError());
            MIX_Quit();
            return;
        }
    }

    if (mixerSons == NULL) {
        return;
    }

    if (numeroSonPommeCharge != NUMERO_SON_POMME || sonPomme == NULL) {
        char chemin[80];
        snprintf(chemin, sizeof(chemin), "sons/son_pomme_%d.mp3", NUMERO_SON_POMME);
        MIX_Audio* nouveauSon = MIX_LoadAudio(mixerSons, chemin, true);
        if (nouveauSon != NULL) {
            if (sonPomme != NULL) {
                MIX_DestroyAudio(sonPomme);
            }
            sonPomme = nouveauSon;
            numeroSonPommeCharge = NUMERO_SON_POMME;
        } else {
            printf("Impossible de charger %s : %s\n", chemin, SDL_GetError());
        }
    }

    if (numeroSonGemmeCharge != NUMERO_SON_GEMME || sonGemme == NULL) {
        char chemin[80];
        snprintf(chemin, sizeof(chemin), "sons/son_gemme_%d.mp3", NUMERO_SON_GEMME);
        MIX_Audio* nouveauSon = MIX_LoadAudio(mixerSons, chemin, true);
        if (nouveauSon != NULL) {
            if (sonGemme != NULL) {
                MIX_DestroyAudio(sonGemme);
            }
            sonGemme = nouveauSon;
            numeroSonGemmeCharge = NUMERO_SON_GEMME;
        } else {
            printf("Impossible de charger %s : %s\n", chemin, SDL_GetError());
        }
    }

    if (!chargementSonMortTente) {
        chargementSonMortTente = 1;
        sonMort = MIX_LoadAudio(mixerSons, "sons/rickroll.mp3", true);
        if (sonMort == NULL) {
            printf("Impossible de charger sons/rickroll.mp3 : %s\n", SDL_GetError());
        }
    }
}

static void SP_Jouer_Son(MIX_Audio* son) {
    if (son != NULL && !MIX_PlayAudio(mixerSons, son)) {
        printf("Impossible de jouer le son : %s\n", SDL_GetError());
    }
}

void SP_Fermer_Sons(void) {
    if (mixerSons != NULL) {
        MIX_Quit();
        mixerSons = NULL;
        sonPomme = NULL;
        sonGemme = NULL;
        sonMort = NULL;
    }
}

static void SP_Initialiser_Corps(void) {
    for (int i = 0; i < LONGUEUR_MAX_SERPENT; i++) {
        corpsX[i] = serpentX;
        corpsY[i] = serpentY;

        if (direction_actuelle == UP) {
            corpsY[i] += (i + 1) * TAILLE_PAS;
        } else if (direction_actuelle == DOWN) {
            corpsY[i] -= (i + 1) * TAILLE_PAS;
        } else if (direction_actuelle == LEFT) {
            corpsX[i] += (i + 1) * TAILLE_PAS;
        } else {
            corpsX[i] -= (i + 1) * TAILLE_PAS;
        }
    }
}

/* Affiche un texte de score légèrement plus grand que le texte debug SDL. */
static void SP_Dessiner_Texte_Score(const char* texte, float x, float y) {
    if (policeScore == NULL) {
        policeScore = TTF_OpenFont("polices/arial_bold.ttf", 18);
        if (policeScore == NULL) {
            printf("Impossible de charger la police du score : %s\n", SDL_GetError());
            return;
        }
    }

    SDL_Color blanc = {255, 255, 255, 255};
    SDL_Surface* surface = TTF_RenderText_Blended(policeScore, texte, 0, blanc);
    if (surface == NULL) {
        printf("Impossible de créer le texte du score : %s\n", SDL_GetError());
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture != NULL) {
        SDL_FRect destination = {x, y, (float)surface->w, (float)surface->h};
        SDL_RenderTexture(renderer, texture, NULL, &destination);
        SDL_DestroyTexture(texture);
    }
    SDL_DestroySurface(surface);
}

void SP_Definir_Texture_Objet(int objet, SDL_Texture* texture) {
    SDL_Texture** textureActuelle = (objet == 0) ? &texturePomme : &textureGemme;
    if (*textureActuelle != texture) {
        SDL_DestroyTexture(*textureActuelle);
        *textureActuelle = texture;
    }
}

SDL_Texture* SP_Obtenir_Texture_Objet(int objet) {
    return (objet == 0) ? texturePomme : textureGemme;
}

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
    if (texturePomme == NULL) {
        texturePomme = SP_Creation_Texture_Depuis_Image(
            "Pomme_1.png", TAILLE_OBJETS, TAILLE_OBJETS);
    }
    if (textureGemme == NULL) {
        textureGemme = SP_Creation_Texture_Depuis_Image(
            "Gemme_1.png", TAILLE_OBJETS, TAILLE_OBJETS);
    }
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
    SP_Initialiser_Sons();
    scoreActuel = 0;
    pommesMangees = 0;
    gemmeVisible = 0;
    taille_corps = 2;
    serpentX = STADE_LARGEUR / 2;
    serpentY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2 + STADE_HAUTEUR / 2;
    direction_actuelle = RIGHT;
    jeuDemarre = 0;
    temps_precedent = 0;
    SP_Initialiser_Corps();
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
        SP_Jouer_Son(sonPomme);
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
        SP_Jouer_Son(sonGemme);
        SP_Compter_Score(200);
        gemmesDetenues++;
        SP_Sauvegarder_Gemmes();
        gemmeVisible = 0;
    }
}

/* Termine la partie quand le serpent touche une case du bord. */
static int SP_Verifier_Collision_Bord(int* etatMenu) {
    int origineX = (FENETRE_LARGEUR - STADE_LARGEUR) / 2;
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;

    if (serpentX < origineX + TAILLE_CELLULE ||
        serpentX + TAILLE_CELLULE > origineX + STADE_LARGEUR - TAILLE_CELLULE ||
        serpentY < origineY + TAILLE_CELLULE ||
        serpentY + TAILLE_CELLULE > origineY + STADE_HAUTEUR - TAILLE_CELLULE) {
        if (textureGameOver != NULL) {
            SDL_DestroyTexture(textureGameOver);
        }

        textureGameOver = SP_Creation_Texture_Depuis_Image(
            "ecran_game_over_1.png", FENETRE_LARGEUR, FENETRE_HAUTEUR);
        SP_Jouer_Son(sonMort);
        *etatMenu = MENU_GAME_OVER;
        return 1;
    }

    return 0;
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
    SP_Dessiner_Texte_Score(texte, FENETRE_LARGEUR / 2 + 5, 8);

    snprintf(texte, sizeof(texte), "Score : %d", scoreActuel);
    SP_Dessiner_Texte_Score(texte, FENETRE_LARGEUR - 180, 8);
    snprintf(texte, sizeof(texte), "Record : %d", meilleurScore);
    SP_Dessiner_Texte_Score(texte, FENETRE_LARGEUR - 180, 32);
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
        SP_Initialiser_Corps();
    }
}

void dessiner_tete(int difficulte, int* etatMenu) {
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
            nombre_pas = 10;//pour rendre le mode hardcore impossible
            break;
    }

    if (!jeuDemarre) {
        temps_precedent = temps_actuel;
    } else if (temps_precedent == 0) {
        temps_precedent = temps_actuel;
    } else if (temps_actuel - temps_precedent >= (Uint32)intervalle) {
        for (int pas = 0; pas < nombre_pas; pas++) {
            for (int i = LONGUEUR_MAX_SERPENT - 1; i > 0; i--) {
                corpsX[i] = corpsX[i - 1];
                corpsY[i] = corpsY[i - 1];
            }
            corpsX[0] = serpentX;
            corpsY[0] = serpentY;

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

    if (SP_Verifier_Collision_Bord(etatMenu)) {
        return;
    }

    SP_Verifier_Collisions_Score();
    SP_Dessiner_Score();

    int nombre_points_corps = taille_corps * (TAILLE_CELLULE / TAILLE_PAS);
    if (nombre_points_corps > LONGUEUR_MAX_SERPENT) {
        nombre_points_corps = LONGUEUR_MAX_SERPENT;
    }

    for (int i = 0; i < nombre_points_corps; i++) {
        int corpsDessineX = corpsX[i] + (TAILLE_CELLULE - TAILLE_CORPS) / 2;
        int corpsDessineY = corpsY[i] + (TAILLE_CELLULE - TAILLE_CORPS) / 2;
        SP_Dessiner_Texture(TEXTURE_CORPS_SERPENT, corpsDessineX, corpsDessineY,
                            TAILLE_CORPS, TAILLE_CORPS);
    }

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
    }
}
static SDL_FRect SP_Rectangle_Bouton_Retour(void) {
    return (SDL_FRect){20.0f, 20.0f, 160.0f, 50.0f};
}

void SP_Dessiner_Bouton_Retour_Menu(void) {
    SDL_FRect bouton = SP_Rectangle_Bouton_Retour();
    if (!boutonRetourInitialise) {
        SP_Creation_Bouton(&boutonRetour, "arial_bold", 24,
                           bouton.x, bouton.y, bouton.w, bouton.h,
                           "RETOUR", NOIR, BLANC);
        boutonRetourInitialise = 1;
    }
    SP_Dessiner_Bouton(boutonRetour);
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

void SP_Dessiner_Ecran_Game_Over(void) {
    if (textureGameOver != NULL) {
        SP_Dessiner_Texture(textureGameOver, 0, 0,
                            FENETRE_LARGEUR, FENETRE_HAUTEUR);
    }

    if (!boutonRejouerInitialise) {
        float largeur = 200.0f;
        float hauteur = 55.0f;
        SP_Creation_Bouton(&boutonRejouer, "arial_bold", 24,
                           (FENETRE_LARGEUR - largeur) / 2,
                           FENETRE_HAUTEUR - 200.0f,
                           largeur, hauteur, "REJOUER", NOIR, BLANC);
        boutonRejouerInitialise = 1;
    }

    SP_Dessiner_Bouton(boutonRejouer);
    char texteScore[64];
    snprintf(texteScore, sizeof(texteScore), "Score : %d", scoreActuel);
    SP_Dessiner_Texte_Score(texteScore,
                            FENETRE_LARGEUR / 2 - 60.0f,
                            FENETRE_HAUTEUR / 4);
    SP_Dessiner_Texte_Score("Echap : menu principal",
                            FENETRE_LARGEUR / 2 - 100.0f,
                            FENETRE_HAUTEUR - 35.0f);
}

void SP_Gestion_Evenements_Game_Over(SDL_Event evenement, int* etatMenu) {
    if (evenement.type == SDL_EVENT_KEY_DOWN) {
        if (evenement.key.key == SDLK_ESCAPE) {
            *etatMenu = MENU_ACCEUIL;
        } else if (evenement.key.key == SDLK_RETURN ||
                   evenement.key.key == SDLK_SPACE) {
            SP_Demarrer_Nouvelle_Partie();
            *etatMenu = MENU_JEU;
        }
    } else if (evenement.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
               boutonRejouerInitialise &&
               evenement.button.x >= boutonRejouer.rect.x &&
               evenement.button.x <= boutonRejouer.rect.x + boutonRejouer.rect.w &&
               evenement.button.y >= boutonRejouer.rect.y &&
               evenement.button.y <= boutonRejouer.rect.y + boutonRejouer.rect.h) {
        SP_Reinitialiser_Corps_Skin();
        SP_Demarrer_Nouvelle_Partie();
        *etatMenu = MENU_JEU;
    }
}
