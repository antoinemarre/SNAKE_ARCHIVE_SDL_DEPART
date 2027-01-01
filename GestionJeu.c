#include <SDL3/SDL.h>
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
#include "GestionFrank.h"
#include "GestionGemmes.h"
#include "GestionSkin.h"
#include "GestionSons.h"

#define LONGUEUR_MAX_SERPENT ((STADE_LARGEUR / TAILLE_PAS) * (STADE_HAUTEUR / TAILLE_PAS))
#define NOMBRE_CASES_JOUABLES ((NOMBRE_CELLULE_LARGEUR - 2) * (NOMBRE_CELLULE_HAUTEUR - 2))
#define CHANCE_APPARITION_GEMME 10

static type_Bouton boutonRetour;
static int boutonRetourInitialise;
static Direction direction_actuelle = RIGHT;
static Direction directionSuivante = RIGHT;
static int distanceDepuisVirage;
static int jeuDemarre;
static int serpentX;
static int serpentY;
static int corpsX[LONGUEUR_MAX_SERPENT];
static int corpsY[LONGUEUR_MAX_SERPENT];
static int nombrePointsCorps;
static int croissanceEnAttente;
static Uint64 temps_precedent;
static int scoreActuel;
static int meilleurScore;
static int scoreInitialise;
static int pommeX;
static int pommeY;
static int pommeVisible;
static SDL_Texture* texturePomme;
static SDL_Texture* textureGemme;
static SDL_Texture* textureGameOver;
static TTF_Font* policeScore;
static TTF_Font* policeAnimationScore;
static type_Bouton boutonRejouer;
static int boutonRejouerInitialise;

typedef struct {
    int points;
    int x;
    int y;
    Uint64 debut;
    int active;
} AnimationPoints;

static AnimationPoints animationsPoints[NOMBRE_ANIMATIONS_POINTS];
static int prochaineAnimationPoints;

static void SP_Gestion_Bouton_Retour(SDL_Event evenement, int* etatMenu);

static int SP_Rectangles_Se_Croisent(int x1, int y1, int largeur1, int hauteur1,
                                     int x2, int y2, int largeur2, int hauteur2) {
    return x1 < x2 + largeur2 && x1 + largeur1 > x2 &&
           y1 < y2 + hauteur2 && y1 + hauteur1 > y2;
}

int SP_Tete_Proche_Centre_Objet(int objetX, int objetY) {
    int centreTeteX = serpentX - (TAILLE_TETE - TAILLE_CELLULE) / 2 + TAILLE_TETE / 2;
    int centreTeteY = serpentY - (TAILLE_TETE - TAILLE_CELLULE) / 2 + TAILLE_TETE / 2;
    int centreObjetX = objetX - (TAILLE_OBJETS - TAILLE_CELLULE) / 2 + TAILLE_OBJETS / 2;
    int centreObjetY = objetY - (TAILLE_OBJETS - TAILLE_CELLULE) / 2 + TAILLE_OBJETS / 2;
    int tolerance = TAILLE_CELLULE / 2;

    return abs(centreTeteX - centreObjetX) <= tolerance &&
           abs(centreTeteY - centreObjetY) <= tolerance;
}

static void SP_Initialiser_Corps(void) {
    nombrePointsCorps = taille_corps * (TAILLE_CELLULE / TAILLE_PAS);
    croissanceEnAttente = 0;
    for (int i = 0; i < nombrePointsCorps; i++) {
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

int SP_Position_Serpent_Couvre(int x, int y, int taille) {
    if (SP_Rectangles_Se_Croisent(serpentX, serpentY, TAILLE_CELLULE, TAILLE_CELLULE,
                                  x, y, taille, taille)) {
        return 1;
    }

    int decalageCorps = (TAILLE_CELLULE - TAILLE_CORPS) / 2;
    for (int i = 0; i < nombrePointsCorps; i++) {
        int corpsDessineX = corpsX[i] + decalageCorps;
        int corpsDessineY = corpsY[i] + decalageCorps;
        if (SP_Rectangles_Se_Croisent(corpsDessineX, corpsDessineY,
                                      TAILLE_CORPS, TAILLE_CORPS,
                                      x, y, taille, taille)) {
            return 1;
        }
    }
    return 0;
}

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

static void SP_Ajouter_Animation_Points(int points, int x, int y) {
    AnimationPoints* animation = &animationsPoints[prochaineAnimationPoints];
    animation->points = points;
    animation->x = x;
    animation->y = y;
    animation->debut = SDL_GetTicks();
    animation->active = 1;
    prochaineAnimationPoints =
        (prochaineAnimationPoints + 1) % NOMBRE_ANIMATIONS_POINTS;
}

static void SP_Dessiner_Animations_Points(void) {
    if (policeAnimationScore == NULL) {
        policeAnimationScore = TTF_OpenFont("polices/arial_bold.ttf", 42);
        if (policeAnimationScore == NULL) {
            printf("Police de l'animation du score indisponible : %s\n",
                   SDL_GetError());
            return;
        }
    }

    Uint64 maintenant = SDL_GetTicks();
    for (int i = 0; i < NOMBRE_ANIMATIONS_POINTS; i++) {
        AnimationPoints* animation = &animationsPoints[i];
        if (!animation->active) {
            continue;
        }
        Uint64 tempsEcoule = maintenant - animation->debut;
        if (tempsEcoule >= DUREE_ANIMATION_POINTS_MS) {
            animation->active = 0;
            continue;
        }

        char texte[32];
        snprintf(texte, sizeof(texte), "+%d", animation->points);
        float progression =
            (float)tempsEcoule / (float)DUREE_ANIMATION_POINTS_MS;
        Uint8 alpha = (Uint8)(255.0f * (1.0f - progression));
        SDL_Surface* surface = TTF_RenderText_Blended(
            policeAnimationScore, texte, 0,
            (SDL_Color){255, 230, 100, alpha});
        if (surface == NULL) {
            printf("Animation des points indisponible : %s\n", SDL_GetError());
            continue;
        }

        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        if (texture != NULL) {
            SDL_FRect destination = {
                (float)animation->x - (float)surface->w / 2.0f,
                (float)animation->y - progression * 55.0f,
                (float)surface->w,
                (float)surface->h
            };
            SDL_RenderTexture(renderer, texture, NULL, &destination);
            SDL_DestroyTexture(texture);
        } else {
            printf("Texture de l'animation des points indisponible : %s\n",
                   SDL_GetError());
        }
        SDL_DestroySurface(surface);
    }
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
    int positionsX[NOMBRE_CASES_JOUABLES];
    int positionsY[NOMBRE_CASES_JOUABLES];
    int nombrePositions = 0;
    pommeVisible = 0;

    for (int ligne = 1; ligne < NOMBRE_CELLULE_HAUTEUR - 1; ligne++) {
        for (int colonne = 1; colonne < NOMBRE_CELLULE_LARGEUR - 1; colonne++) {
            int x = origineX + colonne * TAILLE_CELLULE;
            int y = origineY + ligne * TAILLE_CELLULE;
            if (!SP_Position_Serpent_Couvre(x, y, TAILLE_CELLULE)) {
                positionsX[nombrePositions] = x;
                positionsY[nombrePositions] = y;
                nombrePositions++;
            }
        }
    }

    if (nombrePositions == 0) {
        printf("Aucune position libre pour placer la pomme.\n");
        return;
    }

    int position = rand() % nombrePositions;
    pommeX = positionsX[position];
    pommeY = positionsY[position];
    pommeVisible = 1;
}

static void SP_Placer_Objet(void) {
    SP_Reinitialiser_Gemmes();
    pommeVisible = 0;
    if (rand() % CHANCE_APPARITION_GEMME == 0 && SP_Placer_Gemme()) {
        return;
    }
    SP_Placer_Pomme();
}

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
    if (texturePomme == NULL) {
        texturePomme = SP_Creation_Texture_Depuis_Image(
            "Pomme_1.png", TAILLE_OBJETS, TAILLE_OBJETS);
    }
    scoreInitialise = 1;
}

void SP_Demarrer_Nouvelle_Partie(void) {
    SP_Initialiser_Score();
    SP_Initialiser_Gemmes();
    SP_Initialiser_Sons();
    SP_Initialiser_Frank();
    SP_Reinitialiser_Gemmes();
    scoreActuel = 0;
    taille_corps = 2;
    int origineX = (FENETRE_LARGEUR - STADE_LARGEUR) / 2;
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;
    serpentX = origineX + STADE_LARGEUR / 2;
    serpentY = origineY + STADE_HAUTEUR / 2;
    direction_actuelle = RIGHT;
    directionSuivante = RIGHT;
    distanceDepuisVirage = 0;
    jeuDemarre = 0;
    temps_precedent = 0;
    memset(animationsPoints, 0, sizeof(animationsPoints));
    prochaineAnimationPoints = 0;
    SP_Initialiser_Corps();
    SP_Placer_Objet();
}

static void SP_Compter_Score(int points, int x, int y) {
    scoreActuel += points;
    SP_Ajouter_Animation_Points(points, x, y);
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

static void SP_Verifier_Collision_Pomme(void) {
    if (!pommeVisible || !SP_Tete_Proche_Centre_Objet(pommeX, pommeY)) {
        return;
    }

    int pommeMangeeX = pommeX;
    int pommeMangeeY = pommeY;
    int points = 100;
    pommeVisible = 0;
    SP_Jouer_Son_Pomme();
    SP_Compter_Score(points, pommeMangeeX, pommeMangeeY);
    taille_corps++;
    croissanceEnAttente += TAILLE_CELLULE / TAILLE_PAS;
    SP_Placer_Objet();
}

static void SP_Demarrer_Game_Over(int* etatMenu) {
    SP_Arreter_Frank();
    if (textureGameOver != NULL) {
        SDL_DestroyTexture(textureGameOver);
    }
    textureGameOver = SP_Creation_Texture_Depuis_Image(
        "ecran_game_over_1.png", FENETRE_LARGEUR, FENETRE_HAUTEUR);
    SP_Jouer_Son_Mort();
    *etatMenu = MENU_GAME_OVER;
}

static int SP_Traiter_Evenement_Frank(int evenement, int* etatMenu) {
    if (evenement == FRANK_COLLISION) {
        SP_Demarrer_Game_Over(etatMenu);
        return 1;
    }
    if (evenement == FRANK_VAINCU) {
        SP_Compter_Score(1000, serpentX, serpentY);
    }
    return 0;
}

static int SP_Serpent_Touche_Bord(void) {
    int origineX = (FENETRE_LARGEUR - STADE_LARGEUR) / 2;
    int origineY = (FENETRE_HAUTEUR - STADE_HAUTEUR) / 2;
    return serpentX < origineX + TAILLE_CELLULE ||
           serpentX + TAILLE_CELLULE > origineX + STADE_LARGEUR - TAILLE_CELLULE ||
           serpentY < origineY + TAILLE_CELLULE ||
           serpentY + TAILLE_CELLULE > origineY + STADE_HAUTEUR - TAILLE_CELLULE;
}

static int SP_Serpent_Touche_Corps(void) {
    for (int i = 0; i < nombrePointsCorps; i++) {
        if (serpentX == corpsX[i] && serpentY == corpsY[i]) {
            return 1;
        }
    }
    return 0;
}

static void SP_Dessiner_Score(void) {
    char texte[64];
    int decalageObjet = (TAILLE_OBJETS - TAILLE_CELLULE) / 2;
    if (pommeVisible && texturePomme != NULL) {
        SP_Dessiner_Texture(texturePomme, pommeX - decalageObjet,
                            pommeY - decalageObjet, TAILLE_OBJETS, TAILLE_OBJETS);
    }

    snprintf(texte, sizeof(texte), "Score : %d", scoreActuel);
    SP_Dessiner_Texte_Score(texte, FENETRE_LARGEUR - 180, 8);
    snprintf(texte, sizeof(texte), "Record : %d", meilleurScore);
    SP_Dessiner_Texte_Score(texte, FENETRE_LARGEUR - 180, 32);
}

static Uint64 SP_Intervalle_Deplacement(int difficulte) {
    switch (difficulte) {
        case DIFFICULTE_FACILE:
            return 40;
        case DIFFICULTE_HARDCORE:
            return 10;
        case DIFFICULTE_INTERMEDIAIRE:
        default:
            return 20;
    }
}

static int SP_Direction_Opposee(Direction direction1, Direction direction2) {
    return (direction1 == UP && direction2 == DOWN) ||
           (direction1 == DOWN && direction2 == UP) ||
           (direction1 == LEFT && direction2 == RIGHT) ||
           (direction1 == RIGHT && direction2 == LEFT);
}

void gestion_jeu(SDL_Event event, int* etatMenu) {
    SP_Gestion_Bouton_Retour(event, etatMenu);
    if (*etatMenu != MENU_JEU) {
        SP_Arreter_Frank();
        return;
    }

    if (event.type == SDL_EVENT_KEY_DOWN && !jeuDemarre) {
        direction_actuelle = RIGHT;
        directionSuivante = RIGHT;
        distanceDepuisVirage = 0;
        jeuDemarre = 1;
        temps_precedent = SDL_GetTicks();
        SP_Initialiser_Corps();
        if (pommeVisible &&
            SP_Position_Serpent_Couvre(pommeX, pommeY, TAILLE_CELLULE)) {
            SP_Placer_Pomme();
        }
        return;
    }

    int toucheAppuyee = SP_Gestion_Clavier(event);
    if (toucheAppuyee == -1) {
        return;
    }

    Direction nouvelleDirection = (Direction)toucheAppuyee;
    if (!SP_Direction_Opposee(nouvelleDirection, direction_actuelle)) {
        directionSuivante = nouvelleDirection;
    }
}

static void SP_Executer_Pas(int* etatMenu) {
    if (directionSuivante != direction_actuelle &&
        distanceDepuisVirage >= TAILLE_CELLULE) {
        direction_actuelle = directionSuivante;
        distanceDepuisVirage = 0;
    }

    if (croissanceEnAttente > 0 && nombrePointsCorps < LONGUEUR_MAX_SERPENT) {
        corpsX[nombrePointsCorps] = corpsX[nombrePointsCorps - 1];
        corpsY[nombrePointsCorps] = corpsY[nombrePointsCorps - 1];
        nombrePointsCorps++;
        croissanceEnAttente--;
    }

    for (int i = nombrePointsCorps - 1; i > 0; i--) {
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
    distanceDepuisVirage += TAILLE_PAS;

    if (SP_Serpent_Touche_Bord() || SP_Serpent_Touche_Corps()) {
        SP_Demarrer_Game_Over(etatMenu);
        return;
    }

    SP_Verifier_Collision_Pomme();
    int pointsGemme = SP_Gerer_Gemme();
    if (pointsGemme > 0) {
        SP_Compter_Score(pointsGemme, serpentX, serpentY);
        SP_Placer_Objet();
    }
    int evenementFrank = SP_Gerer_Frank(serpentX, serpentY);
    if (SP_Traiter_Evenement_Frank(evenementFrank, etatMenu)) {
        return;
    }
}

void SP_Mettre_A_Jour_Jeu(int difficulte, int* etatMenu) {
    if (*etatMenu != MENU_JEU) {
        return;
    }

    if (!jeuDemarre) {
        return;
    }

    int evenementFrank = SP_Gerer_Frank(serpentX, serpentY);
    if (SP_Traiter_Evenement_Frank(evenementFrank, etatMenu)) {
        return;
    }

    Uint64 tempsActuel = SDL_GetTicks();
    Uint64 intervalle = SP_Intervalle_Deplacement(difficulte);
    while (tempsActuel - temps_precedent >= intervalle &&
           *etatMenu == MENU_JEU) {
        temps_precedent += intervalle;
        SP_Executer_Pas(etatMenu);
    }
}

void dessiner_tete(void) {
    SP_Dessiner_Score();
    SP_Dessiner_Gemme();

    for (int i = 0; i < nombrePointsCorps; i++) {
        int corpsDessineX = corpsX[i] + (TAILLE_CELLULE - TAILLE_CORPS) / 2;
        int corpsDessineY = corpsY[i] + (TAILLE_CELLULE - TAILLE_CORPS) / 2;
        SP_Dessiner_Texture(TEXTURE_CORPS_SERPENT, corpsDessineX, corpsDessineY,
                            TAILLE_CORPS, TAILLE_CORPS);
    }

    int decalageTete = (TAILLE_TETE - TAILLE_CELLULE) / 2;
    if (direction_actuelle == UP) {
        SP_Dessiner_Texture(TEXTURE_TETE_UP, serpentX - decalageTete,
                            serpentY - decalageTete, TAILLE_TETE, TAILLE_TETE);
    } else if (direction_actuelle == DOWN) {
        SP_Dessiner_Texture(TEXTURE_TETE_DOWN, serpentX - decalageTete,
                            serpentY - decalageTete, TAILLE_TETE, TAILLE_TETE);
    } else if (direction_actuelle == LEFT) {
        SP_Dessiner_Texture(TEXTURE_TETE_LEFT, serpentX - decalageTete,
                            serpentY - decalageTete, TAILLE_TETE, TAILLE_TETE);
    } else {
        SP_Dessiner_Texture(TEXTURE_TETE_RIGHT, serpentX - decalageTete,
                            serpentY - decalageTete, TAILLE_TETE, TAILLE_TETE);
    }
    SP_Dessiner_Frank();
    SP_Dessiner_Animations_Points();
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
    int etaitGameOver = *etatMenu == MENU_GAME_OVER;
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
    if (etaitGameOver && *etatMenu != MENU_GAME_OVER) {
        SP_Arreter_Son_Mort();
    }
}
