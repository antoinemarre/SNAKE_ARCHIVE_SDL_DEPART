## Sommaire

- [Utilisation des textures](#utilisation-des-textures)
 - [Utilisation des zones de texte](#utilisation-des-zones-de-texte)
 - [Utilisation des boutons](#utilisation-des-boutons)
  
---

# UTILISATION DES TEXTURES 

---

### Déclarer une texture ( 2 étapes ) 

📄 **A faire dans :** `VariablesGlobales.h`
💻 **Code C** : ``` extern SDL_Texture* maTexture; ```

Le mot-clé `extern` indique que la variable existe dans un autre fichier.

📄 **A faire dans :** `VariablesGlobales.c`
💻 **Code C** : `SDL_Texture* maTexture = NULL;`

⚠️ Cette déclaration ne doit apparaître qu'une seule fois dans le projet.

---

#### 🛠️ Sous-programmes disponibles pour la création de textures
---

### **⌘ SP_Creation_Texture_Rectangle()**

##### 📄 Appel dans : `InitialisationTexture.c / InitialisationTexture.h`
##### 📚 Bibliothèque associée : `OutilsDessin.c` / `OutilsDessin.h`

##### 💻 **Code C - Prototype:** Création d'une texture rectangle colorée 

```c
SDL_Texture* SP_Creation_Texture_Rectangle( int largeur_texture, int hauteur_texture, SDL_Color Couleur_fond );
```

##### 💻 **Code C - Exemple :**

```c
maTexture = SP_Creation_Texture_Rectangle( TAILLE_CELLULE, TAILLE_CELLULE, ROUGE);
```

---

### **⌘ SP_Creation_Texture_Depuis_Image()**

##### 📚 Bibliothèque associée : `OutilsDessin.c` / `OutilsDessin.h`

##### 💻 **Code C - Prototype :** Création d'une texture depuis une image PGN 
```c
SDL_Texture* SP_Creation_Texture_Depuis_Image( char* nom_fichier_image, int largeur_texture, int hauteur_texture );
```

##### 💻 **Code C - Exemple :** 

```c
maTexture = SP_Creation_Texture_Depuis_Image(  "jungle.png", FENETRE_LARGEUR, FENETRE_HAUTEUR);
```
---
### **⌘ SP_Creation_Cercle_Dans_Texture_Carre()**

##### 📚 Bibliothèque associée : `OutilsDessin.c` / `OutilsDessin.h`

##### 💻 **Code C - Prototype :** Création d'une texture carrée avec un cercle intérieur coloré 


```c
SDL_Texture* SP_Creation_Cercle_Dans_Texture_Carre( float radius, int tailleCarre, SDL_Color couleur );
```


##### 💻 **Code C - Exemple:** 
```c
maTexture = SP_Creation_Cercle_Dans_Texture_Carre( 0.8*TAILLE_CELLULE, TAILLE_CELLULE, ROUGE ) ; 
```
---

### **⌘ SP_Copier_Texture_Dans_Texture()**

##### 📚 Bibliothèque associée : `OutilsDessin.c` / `OutilsDessin.h`

##### 💻 **Code C - Prototype :** Copier une texture dans une autre

```c
void SP_Copier_Texture_Dans_Texture( float x, float y, SDL_Texture* texture_cible, SDL_Texture*  texture_source );
```

##### 💻 **Code C - Exemple:** 
```c
SP_Copier_Texture_Dans_Texture( 0 , 0 , maTextureDestination , maTextureSource ) ; 
```

---
#### 🛠️ Sous-programmes disponibles pour dessiner les textures dans le renderers
---

### **⌘ SP_Dessiner_Texture()**
##### 📚 Bibliothèque associée : `OutilsDessin.c` / `OutilsDessin.h`
##### 💻 **Code C - Prototype :** Dessiner une texture dans le renderer

```c
void SP_Dessiner_Texture(SDL_Texture* texture, int x , int y , int largeur_texture , int hauteur_texture)
```

##### 💻 **Code C - Exemple:** 
```c
SP_Dessiner_Texture(maTexture, 10 , 20 , 10*TAILLE_CELLULE , 5*TAILLE_CELLULE) , 
```
---

# UTILISATION DES ZONES DE TEXTE
---

#### Déclarer une zone de texte ( 2 étapes )

📄 **A faire dans :** `VariablesGlobales.h`
💻 **Code C** : ``` extern type_ZoneTexte maZoneTexte; ```

Le mot-clé `extern` indique que la variable existe dans un autre fichier.

📄 **A faire dans :** `VariablesGlobales.c`
💻 **Code C** : `type_ZoneTexte maZoneTexte = NULL;`

---
#### 🛠️ Sous-programmes disponibles pour la création des zones de textes
---


### **⌘ SP_Creation_Zone_Texte()**


##### 📚 Bibliothèque associée : `OutilsZoneTexte.c` / `OutilsZoneTexte.h`
##### 💻 **Code C - Prototype:** Création d'une zone de texte avec choix de la police de caratères et la taille de cette police
```c
SP_Creation_Zone_Texte (type_ZoneTexte* zoneTexte,char* nomPolice,float taillePolice,float x,float y) 
```
##### 💻 **Code C - Exemple :**

```c
SP_Creation_Zone_Texte (maZoneTexte,"arial_bold",10,25,30,) 
```
---



### **⌘ SP_Dessiner_Zone_Texte()**
##### 📚 Bibliothèque associée : `OutilsZoneTexte.c` / `OutilsZoneTexte.h`
##### 💻 **Code C - Prototype:** Dessin d'une zone de texte  dans le renderer

```c
SP_Dessiner_Zone_Texte (type_ZoneTexte zoneTexte , char* text , SDL_Color textColor )
```
##### 💻 **Code C - Exemple :**
```c
SP_Dessiner_Zone_Texte (maZoneTexte ,"Salut et Bienvenu", ROUGE )
```

---
# UTILISATION DES BOUTONS
---

### Déclarer un bouton ou une liste de boutons ( 2 étapes ) 

📄 **A faire dans :** `VariablesGlobales.h`
💻 **Code C** : ``` extern type_Bouton ListeBouton_Menu_Accueil[3]; ```

Le mot-clé `extern` indique que la variable existe dans un autre fichier.

📄 **A faire dans :** `VariablesGlobales.c`
💻 **Code C** : `type_Bouton ListeBouton_Menu_Accueil[3];`

---
#### 🛠️ Sous-programmes disponibles pour la création des boutons
---

### **⌘ SP_Creation_Bouton()**
##### 📚 Bibliothèque associée : `OutilsBouton.c` / `OutilsBouton.h`
##### 💻 **Code C - Prototype:** Création d'un bouton avec l'ensemble de ses paramètres

```c
void SP_Creation_Bouton (type_Bouton *button, char* nomPolice,float taillePolice,float x,float y,float h,float w,char* text,SDL_Color textColor,SDL_Color backGroundColor); 

```

##### 💻 **Code C - Exemple :**

```c
SP_Creation_Bouton(ListeBouton_Menu_Accueil,"arial_bold",20,0,TAILLE_CELLULE,4*TAILLE_CELLULE,TAILLE_CELLULE,"PARAMETRES",BLEU_CLAIR,ROUGE);
SP_Creation_Bouton(ListeBouton_Menu_Accueil+1,"arial_bold",20,0,2*TAILLE_CELLULE,4*TAILLE_CELLULE,TAILLE_CELLULE,"JOUER",BLEU_CLAIR,ROUGE);
SP_Creation_Bouton(ListeBouton_Menu_Accueil+2,"arial_bold",20,0,3*TAILLE_CELLULE,4*TAILLE_CELLULE,TAILLE_CELLULE,"QUITTER",BLEU_CLAIR,ROUGE);
```

---
### **⌘ void SP_Creation_Bouton_Texture()**
##### 📚 Bibliothèque associée : `OutilsBouton.c` / `OutilsBouton.h`
##### 💻 **Code C - Prototype:** Création d'un bouton sans texte mais rempli par une texture au choix

```c
void SP_Creation_Bouton_Texture(type_Bouton *button,float x, float y,float w, float h,SDL_Texture *texture)
```
##### 💻 **Code C - Exemple :**

```c
SP_Creation_Bouton_Texture(ListeBouton_Menu_Accueil,10,15, 5*TAILLE_CELLULE,4*TAILLE_CELLULE float h,maTexture);
```

---
#### 🛠️ Sous-programmes disponibles pour le dessin des boutons dand le renderer
---
### **⌘ void SP_Dessiner_Bouton()**
##### 📚 Bibliothèque associée : `OutilsBouton.c` / `OutilsBouton.h`
##### 💻 **Code C - Prototype:** Dessin d'un bouton dans le renderer

```c
void SP_Dessiner_Bouton(type_Bouton button ) ; 
```

##### 💻 **Code C - Exemple :**

```c
SP_Dessiner_Bouton(ListeBouton_Menu_Accueil[0]) ;
SP_Dessiner_Bouton(ListeBouton_Menu_Accueil[1]) ;
SP_Dessiner_Bouton(ListeBouton_Menu_Accueil[2]) ;
```


---
#### 🛠️ Sous-programmes disponibles pour utiliser les boutons 
---
### ⌘ int SP_Surveillance_Bouton()
##### 📚 Bibliothèque associée : `OutilsBouton.c` / `OutilsBouton.h`
##### 💻 **Code C - Prototype:** Permet de surveiller l'état d'un bouton par rapport à un click de souris

```c
int SP_Surveillance_Bouton(SDL_Event e,type_Bouton* boutonToCheck,int nbBouton)
```

##### 💻 **Code C - Exemple :**

```c
int flag = SP_Surveillance_Bouton(e, ListeBouton_Menu_Accueil, 3);

if (flag == 0)  {
    printf("Tu viens d'appuyer sur ListeBouton_Menu_Accueil[0] \n") ;
}

else if (flag == 1)  {
    printf("Tu viens d'appuyer sur ListeBouton_Menu_Accueil[1] \n") ;
}

else if (flag == 1)  {
    printf("Tu viens d'appuyer sur ListeBouton_Menu_Accueil[2] \n") ;
}
```