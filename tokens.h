#include <assert.h>
#include <string.h>
#include <stdlib.h>

//Tokens
#define T_OPERATOR 100
#define T_PROCEDURE 101
#define T_INTEGER 102

#define T_OTHERS  500

#define T_Alguma_Coisa 120

#define T_ID 600


//Pilha
struct NoPilha {
    char val;
    struct NoPilha * prox;
};

struct Pilha {
    struct NoPilha * topo;
    struct NoPilha * fundo;
};

struct Pilha * criaPilha();

void empilha(struct Pilha * p, char c);
char desempilha(struct Pilha * p);
void dumpPilha(struct Pilha * p);
void destroiPilha(struct Pilha ** p);
int pilhaVazia(struct Pilha * p);