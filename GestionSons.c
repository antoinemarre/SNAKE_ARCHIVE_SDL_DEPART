#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <stdio.h>

#include "VariablesGlobales.h"
#include "GestionSons.h"

static MIX_Mixer* mixerSons;
static MIX_Audio* sonPomme;
static MIX_Audio* sonGemme;
static MIX_Audio* sonMort;
static MIX_Audio* sonFrank;
static MIX_Track* pisteFrank;
static int musiqueFrankJoue = 0;
static int initialisationSonsTentee = 0;
static int numeroSonPommeCharge = 0;
static int numeroSonGemmeCharge = 0;
static int chargementSonMortTente = 0;

void SP_Initialiser_Sons(void) {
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
    if (sonFrank == NULL) {
        sonFrank = MIX_LoadAudio(mixerSons, "sons/frank.mp3", true);
        if (sonFrank == NULL) {
            printf("Impossible de charger sons/frank.mp3 : %s\n", SDL_GetError());
        }
    }
    if (pisteFrank == NULL) {
        pisteFrank = MIX_CreateTrack(mixerSons);
        if (pisteFrank == NULL) {
            printf("Impossible de créer la piste audio de Frank : %s\n", SDL_GetError());
        }
    }
}

static void SP_Jouer_Son(MIX_Audio* son) {
    if (mixerSons != NULL && son != NULL && !MIX_PlayAudio(mixerSons, son)) {
        printf("Impossible de jouer le son : %s\n", SDL_GetError());
    }
}

void SP_Jouer_Son_Pomme(void) {
    SP_Jouer_Son(sonPomme);
}

void SP_Jouer_Son_Gemme(void) {
    SP_Jouer_Son(sonGemme);
}

void SP_Jouer_Son_Mort(void) {
    SP_Jouer_Son(sonMort);
}

void SP_Arreter_Musique_Frank(void) {
    if (pisteFrank != NULL && musiqueFrankJoue) {
        if (!MIX_StopTrack(pisteFrank, 0)) {
            printf("Impossible d'arrêter la musique de Frank : %s\n", SDL_GetError());
        }
        musiqueFrankJoue = 0;
    }
}

void SP_Jouer_Musique_Frank(void) {
    if (sonFrank == NULL || pisteFrank == NULL) {
        return;
    }
    if (!MIX_SetTrackAudio(pisteFrank, sonFrank)) {
        printf("Impossible de préparer la musique de Frank : %s\n", SDL_GetError());
        return;
    }
    SDL_PropertiesID options = SDL_CreateProperties();
    if (options == 0) {
        printf("Impossible de préparer la lecture en boucle de Frank : %s\n", SDL_GetError());
        return;
    }
    if (!SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, -1)) {
        printf("Impossible de configurer la musique en boucle de Frank : %s\n", SDL_GetError());
        SDL_DestroyProperties(options);
        return;
    }
    if (!MIX_PlayTrack(pisteFrank, options)) {
        printf("Impossible de jouer sons/frank.mp3 : %s\n", SDL_GetError());
    } else {
        musiqueFrankJoue = 1;
    }
    SDL_DestroyProperties(options);
}

void SP_Fermer_Sons(void) {
    if (mixerSons == NULL) {
        return;
    }
    SP_Arreter_Musique_Frank();
    if (pisteFrank != NULL) {
        MIX_DestroyTrack(pisteFrank);
        pisteFrank = NULL;
    }
    MIX_DestroyAudio(sonPomme);
    MIX_DestroyAudio(sonGemme);
    MIX_DestroyAudio(sonMort);
    MIX_DestroyAudio(sonFrank);
    sonPomme = NULL;
    sonGemme = NULL;
    sonMort = NULL;
    sonFrank = NULL;
    MIX_Quit();
    mixerSons = NULL;
}
