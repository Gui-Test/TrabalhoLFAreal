#include <assert.h>
#include <string.h>
#include <stdlib.h>

//Tokens if|then|begin|end|procedure|function|while|do 
#define T_OPERATOR 101
#define T_INTEGER 102

#define T_EXPR 103

#define T_IF 104
#define T_THEN 105
#define T_BEGIN 106
#define T_END 107
#define T_PROCEDURE 108
#define T_FUNCTION 109
#define T_WHILE 110
#define T_DO 111
#define T_ATRB 112
#define T_VAR 113

#define T_TYPES 114

#define T_PP 115
#define T_PV 116
#define T_PAREESQ 117
#define T_PAREDIR 118
#define T_IGUAL 119

#define T_OTHERS  500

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