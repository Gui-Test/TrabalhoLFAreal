#include <assert.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FITA 100000
#define MAX_ESTADOS 1000

#define ACEITA 0
#define REJEITA 1
#define EM_PROCESSO -1

struct NoPilha {
    char val;
    struct NoPilha * prox;
};

struct Pilha {
    struct NoPilha * topo;
    struct NoPilha * fundo;
};

struct Pilha * criaPilha();

/* PILHAS */
void empilhaW(struct Pilha * p, char * s);
void empilha(struct Pilha * p, char c);
char desempilha(struct Pilha * p);
void dumpPilha(struct Pilha * p);
void destroiPilha(struct Pilha ** p);
struct Pilha * clonarPilha(struct Pilha * p);
int pilhaVazia(struct Pilha * p);

/* AUTOMATOS */
int aceitaViaEstadoFinal(struct Pilha * pilha, char * s);
