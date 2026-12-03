#include <stdio.h>
#include <stdlib.h>
#include "def.h"
#include "tokens.h"
#include "lex.yy.c"

int main( int argc, char **argv ){
    struct Pilha * p = criaPilha();

    //char aceita[] = "aaabbb";
    //char rejeita[] = "baaabbb";

    //int a = aceitaViaEstadoFinal(p, aceita);
    //printf("Aceita %s? %s\n", aceita, a == ACEITA ? "Sim" : "Nao");
    //destroiPilha(&p);

    //p = criaPilha();
    //a = aceitaViaEstadoFinal(p, rejeita);
    //printf("Aceita %s? %s\n", rejeita, a == ACEITA ? "Sim" : "Nao");
    //destroiPilha(&p);
    

    int token, status = EM_PROCESSO;;

    ++argv, --argc;  /* skip over program name */
    if ( argc > 0 )
        yyin = fopen( argv[0], "r" );
    else
        yyin = stdin;

    token = yylex();
    while(token != 0 && status != REJEITA){
        dumpPilha(p);
        switch(token){
        case T_OPERATOR:
            printf("::operador\n");
            break;
        case T_EXPR:
            printf("::expr\n");
            break;
        case T_ATRB:
            printf("::atrib\n");
            break;
        case T_ID:
            printf("::id\n");
            if(! pilhaVazia(p)){
                switch(p->topo->val){
                    case 'I':
                        desempilha(p);
                        break;
                    case ')':
                        desempilha(p);
                        empilhaW(p, ":T)");
                        break;
                    default:
                        status = REJEITA;
                }
            }else{
                assert(0);
            }
            break;
        case T_PP:
            printf("::dois_pontos\n");
            if(! pilhaVazia(p) && p->topo->val == ':'){
                desempilha(p);
            }
            break;
        case T_PV:
            printf("::ponto_virgula\n");
            if(! pilhaVazia(p) && p->topo->val == ';'){
                desempilha(p);
            }
        case T_PAREESQ:
            printf("::pareesq\n");
            if(p->topo->val == '('){
                desempilha(p);
                //empilhaW(p, "A"); // empilha ARGUMENTOS quaisquer
                //empilhaW("A:T;");
            }else{
                status = REJEITA;
            }
            break;
        case T_PAREDIR:
            printf("::paredir\n");
            switch(p->topo->val){
                case ')':
                    desempilha(p);
                    empilhaW(p, ":");
                    break;
                case 'A':
                    desempilha(p);
            }
            break;
        case T_IGUAL:
            printf("::igual\n");
            break;
        case T_THEN:
            printf("::then\n");
            break;
        case T_DO:
            printf("::do\n");
            break;
        case T_BEGIN:
            printf("::begin\n");
            if(p->topo->val == 'B'){
                desempilha(p);
                empilhaW(p, "SE;");
            }
            break;
        case T_END:
            printf("::end\n");
            if(p->topo->val == 'E'){
                desempilha(p);
                empilhaW(p, ";");
            }
            break;
        case T_BEGINEND:
            printf("::beginend\n");
            if(p->topo->val == 'B'){
                desempilha(p);
                empilhaW(p, ";");
            }
            break;
        case T_FUNCTION:
            printf("::function\n");
            // nao le nada da pilha
            empilhaW(p, "I():T;");
            break;
        case T_PROCEDURE:
            printf("::procedure\n");
            empilhaW(p, "I();");
            break;
        case T_IF:
            printf("::if\n");
            break;
        case T_WHILE:
            printf("::while\n");
            break;
        case T_VAR:
            printf("::var\n");
            break;
        case T_TYPE:
            printf("::type\n");
            if(p->topo->val == 'T'){
                desempilha(p);
            }else{
                status = REJEITA;
            }
            break;
        default:
            status = REJEITA;
        }

        if(token == T_ALGUMA_COISA){
            printf("::alguma coisa = %s\n", yytext);
            assert(0); // fail insta
        }
        
        if(token==T_OTHERS){
            printf("::outro = %s\n", yytext);
            assert(0); // fail insta
        }
        token = yylex();

        if(!pilhaVazia(p)){
            printf("Topo : %c \n", p->topo->val);
        }
    }

    if(pilhaVazia(p) && status != REJEITA)
        printf("Palavra aceita.");
    else
        printf("Palavra rejeitada.");

    destroiPilha(&p);

    return 0;
}