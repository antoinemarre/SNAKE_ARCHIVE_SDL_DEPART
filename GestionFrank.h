#ifndef GESTIONFRANK_H_INCLUDED
#define GESTIONFRANK_H_INCLUDED

enum {
    FRANK_AUCUN_EVENEMENT,
    FRANK_COLLISION,
    FRANK_VAINCU
};

void SP_Initialiser_Frank(void);
void SP_Arreter_Frank(void);
int SP_Gerer_Frank(int serpentX, int serpentY);
void SP_Dessiner_Frank(void);

#endif // GESTIONFRANK_H_INCLUDED
