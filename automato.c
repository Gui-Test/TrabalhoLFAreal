#include <stdio.h>
#include <stdlib.h>
#include "def.h"



char estados[MAX_ESTADOS] = {0};

int aceitaViaEstadoFinal(struct Pilha * pilha, char * fita){
    
    int q, pos;
    int lenFita = strlen(fita);
    q = 0;

    for(pos=0; pos < lenFita+1 ; pos++){
        //printf(">inicio\n");
        //dumpPilha(pilha);
        //printf("\n>fim\n");
        switch(q){
        case 0:
            switch(fita[pos]){
            case 'a':
                q = 0;
                // ignora pilha na leitura
                empilhaW(pilha, "B");
                break;
            case 'b':
                q = 1;
                if(!pilhaVazia(pilha) && desempilha(pilha) != 'B')
                    return REJEITA;
                // nao empilha nada
                break;
            case 0: // fim da fita
                if(pilhaVazia(pilha))
                    return ACEITA;
                break;
            }
            break;
        case 1:
            switch(fita[pos]){
            case 'a':
                return REJEITA;
                break;
            case 'b':
                q = 1;
                if(!pilhaVazia(pilha) && desempilha(pilha) != 'B')
                    return REJEITA;
                // nao empilha nada
                break;
            case 0: // fim da fita
                if(pilhaVazia(pilha))
                    return ACEITA;
                break;
            }
            break;
            
        case 2: 
            return ACEITA; // aceita pois chegou em estado final
        default:
            assert(0);
        }
    }
    return REJEITA; // rejeita
}
