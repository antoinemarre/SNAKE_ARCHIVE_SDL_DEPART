.DEFAULT_GOAL := all

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
CC = ../Outils/ucrt64/bin/gcc.exe
CFLAGS = -Wall -g -MMD -MP \
         -I../SDL3/include \
         -I../SDL3_image/include \
         -I../SDL3_ttf/include \
         -I../SDL3_mixer/include
LDFLAGS = -L../SDL3/lib \
          -L../SDL3_image/lib \
          -L../SDL3_ttf/lib \
          -L../SDL3_mixer/lib \
          -mwindows
LIBS = -lSDL3main -lSDL3 -lSDL3_image -lSDL3_ttf -lSDL3_mixer -lm
ROOT_TARGET := SNAKE.exe
OBJDIR := objet/windows
else
CC = clang
PKG_CONFIG ?= pkg-config
SDL_PACKAGES := sdl3 sdl3-image sdl3-ttf
SDL3_MIXER_PREFIX ?= $(shell $(PKG_CONFIG) --variable=prefix sdl3-mixer 2>/dev/null)
CFLAGS = -Wall -g -MMD -MP $(shell $(PKG_CONFIG) --cflags $(SDL_PACKAGES) 2>/dev/null) \
         -I$(SDL3_MIXER_PREFIX)/include
SDL_LIBS = $(shell $(PKG_CONFIG) --libs $(SDL_PACKAGES) 2>/dev/null) \
           -L$(SDL3_MIXER_PREFIX)/lib -lSDL3_mixer -lm
ROOT_TARGET := SNAKE
OBJDIR := objet/macos

.PHONY: check-deps
check-deps:
	@command -v "$(PKG_CONFIG)" >/dev/null 2>&1 || { \
		echo "Erreur : pkg-config est requis. Installez-le avec Homebrew : brew install pkgconf"; \
		exit 1; \
	}
	@"$(PKG_CONFIG)" --exists $(SDL_PACKAGES) || { \
		echo "Erreur : SDL3, SDL3_image et SDL3_ttf sont requis."; \
		echo "Installez-les avec Homebrew : brew install sdl3 sdl3_image sdl3_ttf"; \
		exit 1; \
	}
	@"$(PKG_CONFIG)" --modversion sdl3-mixer >/dev/null 2>&1 || { \
		echo "Erreur : SDL3_mixer est requis."; \
		echo "Installez-le avec Homebrew : brew install sdl3_mixer"; \
		exit 1; \
	}
endif

SRCS := main.c \
        VariablesGlobales.c \
        GestionSons.c \
        GestionFrank.c \
        GestionGemmes.c \
        GestionJeu.c \
        GestionSkin.c \
        GestionGraphismes.c \
        GestionMenuAccueil.c \
        GestionMenuParametrage.c \
        InitialisationJeu.c \
        InitialisationTexture.c \
        Bibliotheque_source/Initialisation_SDL.c \
        Bibliotheque_source/OutilsBoiteSaisie.c \
        Bibliotheque_source/OutilsBouton.c \
        Bibliotheque_source/OutilsCouleur.c \
        Bibliotheque_source/OutilsDessin.c \
        Bibliotheque_source/OutilsEvenement.c \
        Bibliotheque_source/OutilsZoneTexte.c

OBJS := $(SRCS:%.c=$(OBJDIR)/%.o)
DEPS := $(OBJS:.o=.d)
OBJDIRS := $(sort $(dir $(OBJS)))

.PHONY: all clean rebuild

all: $(ROOT_TARGET)
	@echo Compilation terminee : $(ROOT_TARGET)

ifeq ($(OS),Windows_NT)
$(ROOT_TARGET): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) $(LIBS) -o "$@"

$(OBJDIR)/%.o: %.c | $(OBJDIRS)
	$(CC) $(CFLAGS) -c "$<" -o "$@"

$(OBJDIRS):
	@if not exist "$@" mkdir "$@"

clean:
	- del /F /Q "$(ROOT_TARGET)"
	- if exist "$(OBJDIR)" rmdir /S /Q "$(OBJDIR)"
else
$(ROOT_TARGET): $(OBJS) | check-deps
	$(CC) $(OBJS) $(SDL_LIBS) -o "$@"

$(OBJDIR)/%.o: %.c | $(OBJDIRS) check-deps
	$(CC) $(CFLAGS) -c "$<" -o "$@"

$(OBJDIRS):
	mkdir -p "$@"

clean:
	rm -f "$(ROOT_TARGET)"
	rm -rf "$(OBJDIR)"
endif

rebuild: clean
	$(MAKE) all

-include $(DEPS)