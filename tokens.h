#include <assert.h>
#include <string.h>
#include <stdlib.h>

//Tokens if|then|begin|end|procedure|function|while|do 
#define T_OPERATOR 101
#define T_EXPR 102
#define T_ATRB 103
#define T_ID 200

#define T_PP 300
#define T_PV 301
#define T_PAREESQ 302
#define T_PAREDIR 303
#define T_IGUAL 304
/* Pode ser usado reconhecer < > diretamente, devemos fazer? 
 *   Ignoremos por hora.
 */

#define T_THEN 400
#define T_DO 401
#define T_BEGIN 402
#define T_END 403
#define T_FUNCTION 404
#define T_PROCEDURE 405
#define T_IF 406
#define T_WHILE 407
#define T_VAR 408
#define T_TYPE 409
#define T_BEGINEND 410

/* Caso chegar a retornar algum dos codigos abaixo entao a linguagem nao eh reconhecida, devido ao nao reconhecimento do token. */
#define T_OTHERS  -500 
#define T_ALGUMA_COISA -501



//Pilha
//struct NoPilha {
//    char val;
//    struct NoPilha * prox;
//};
//
//struct Pilha {
//    struct NoPilha * topo;
//    struct NoPilha * fundo;
//};
//
//struct Pilha * criaPilha();
//
//void empilha(struct Pilha * p, char c);
//char desempilha(struct Pilha * p);
//void dumpPilha(struct Pilha * p);
//void destroiPilha(struct Pilha ** p);
//int pilhaVazia(struct Pilha * p);

/*
   struct Pilha *pil = criaPilha();
    int estado = 0, estadofinal = 101;
    int token;
    char *string, car;
    empilha(pil,'S');

    begin[ \t\n]+end   {
        printf( "An begin: %s\n", yytext );
	return T_BEGINEND;
}
*/