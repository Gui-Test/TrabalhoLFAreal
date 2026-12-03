#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include "def.h"

/*
struct NoPilha {
    char val;
    struct NoPilha * prox;
};

struct Pilha {
    struct NoPilha * topo;
    struct NoPilha * fundo;
};
*/

struct NoPilha * criaNo(char c){
    struct NoPilha * no = malloc(sizeof(struct NoPilha));
    assert(no);
    no->val = c;
    no->prox=NULL;
    return no;
}

void destroiNo(struct NoPilha ** no){
    assert(no && *no);
    free(*no);
    *no=NULL;
}

struct Pilha * criaPilha(){
    struct Pilha * p = malloc(sizeof(struct Pilha));
    assert(p);
    p->topo = NULL;
    p->fundo = NULL;
    return p;
}

int pilhaVazia(struct Pilha * p){
    assert(p);
    return !(p->fundo);
}

void destroiPilha(struct Pilha ** p){
    struct NoPilha *no, *anterior;
    assert(p && *p);

    for(no = (*p)->fundo ; no && no->prox ; ){
        anterior = no;
        no = no->prox;
        destroiNo(&anterior);
    }
    if(no)
        destroiNo(&no);
        
    free(*p);
    *p = NULL;
    return;
}

void empilha(struct Pilha * p, char c){
    struct NoPilha * no = criaNo(c);
    if(pilhaVazia(p)){
        p->fundo = p->topo = no;
    }else{
        p->topo->prox = no;
        p->topo = no;
    }
}

void empilhaW(struct Pilha * p, char * s){
    char c;
    for(int i = strlen(s); i > 0 ; i--){
        c = *(s+i-1);
    
        struct NoPilha * no = criaNo(c);
        if(pilhaVazia(p)){
            p->fundo = p->topo = no;
        }else{
            p->topo->prox = no;
            p->topo = no;
        }
    }
    //dumpPilha(p);
}

char desempilha(struct Pilha * p){
    assert(p);
    assert(p->topo);
    char c = p->topo->val;
    struct NoPilha * ultimoNo = p->fundo; // inicia pelo mais baixo na pilha
    struct NoPilha * anterior; // a ser determinado

    if(! ultimoNo->prox){
        /* apenas 1 elemento na pilha */
        anterior = NULL;
        destroiNo(&ultimoNo);
        p->topo = p->fundo = NULL;
        return c;
    }else{
        /* mais que 1 elemento na pilha */
        for( ; ultimoNo->prox ; ultimoNo = ultimoNo->prox ){
            anterior = ultimoNo;
        }
    }

    //printf("Valor %c.\n", ultimoNo->val);
    
    destroiNo(&ultimoNo);
    assert(!ultimoNo); // passa se ultimoNo eh null
    anterior->prox = NULL;
    p->topo = anterior;

    return c;
}

void reverse(char str[]){
    size_t left = 0;
    size_t right = strlen(str);

    // Swap characters from both ends
    while (left < right){
        right--;

        char temp = str[left];
        str[left] = str[right];
        str[right] = temp;

        left++;
    }
}

void dumpPilha(struct Pilha * p){
    struct NoPilha * no;
    int i;
    char str[10000];
    printf("DUMP_PILHA (topo -> fundo) = ");
    for(i=0, no = p->fundo; no ; no = no->prox, i++)
        sprintf(str+i, "%c", no->val);
        //printf("%i=%c.\n", i, no->val);
    str[i]=0;
    reverse(str);
    printf("%s\n", str);
        
    fflush(stdout);
}

struct Pilha * clonarPilha(struct Pilha * p){
    assert(p);
    struct Pilha * c = criaPilha();
    struct NoPilha *no;
    
    for(no = p->fundo; no; no=no->prox){
        empilha(c, no->val);
    }
    

    return c;
}