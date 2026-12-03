/* scanner for a toy Pascal-like language */
     
%{
/* need this for the call to atof() below */
#include <math.h>
%}
     
DIGIT    [0-9]
ID       [a-z][a-z0-9]*
 
%option noyywrap 
%%
     
{DIGIT}+    {
                 printf( "An integer: %s (%d)\n", yytext,
                         atoi( yytext ) );
						 return T_INTEGER;
                 }
     
{DIGIT}+"."{DIGIT}*        {
                 printf( "A float: %s (%g)\n", yytext,
                         atof( yytext ) );
						 return T_OTHERS;
                 }
     
if      {
        printf( "An if: %s\n", yytext );
	return T_IF;
        }

then    {     
        printf( "An then: %s\n", yytext );
	return T_THEN;
                 }

begin   {
        printf( "An begin: %s\n", yytext );
	return T_BEGIN;
        }

end     {
        printf( "An end: %s\n", yytext );
	return T_END;
        }

procedure  {
                printf( "An procedure: %s\n", yytext );
		return T_PROCEDURE;
        }

function  {
                printf( "An function: %s\n", yytext );
		return T_FUNCTION;
        }

while   {
                printf( "A while: %s\n", yytext );
		return T_WHILE;
        }

do      {
                printf( "A do: %s\n", yytext );
		return T_DO;
        }

var     {
                printf( "Declaracao variavel: %s\n", yytext );
		return T_VAR;
        }

integer|float|char|real     {
                printf( "Tipo: %s\n", yytext );
		return T_VAR;
        }

:=      {
                printf( "Uma atribuicao: %s\n", yytext );
		return T_ATRB;
        }

:      {
                printf( "2 pontos: %s\n", yytext );
		return T_PP;
        }

;      {
                printf( "ponto-virgula: %s\n", yytext );
		return T_PV;
        }

"("      {
                printf( "abre-parenteses: %s\n", yytext );
		return T_PAREESQ;
        }

")"      {
                printf( "fecha-parenteses: %s\n", yytext );
		return T_PAREDIR;
        }

=      {
                printf( "igual: %s\n", yytext );
		return T_IGUAL;
        }


{ID}[ \t\n]+">"[ \t\n]+{ID}|{ID}[ \t\n]+"<"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+">"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+"<"[ \t\n]+{ID}|{ID}[ \t\n]+">"[ \t\n]+{DIGIT}+|{ID}[ \t\n]+"<"[ \t\n]+{DIGIT}+|{ID}[ \t\n]+"+"[ \t\n]+{ID}|{ID}[ \t\n]+"-"[ \t\n]+{ID}|{ID}[ \t\n]+"*"[ \t\n]+{ID}|{ID}[ \t\n]+"/"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+"+"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+"-"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+"*"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+"/"[ \t\n]+{ID}|{ID}[ \t\n]+"+"[ \t\n]+{DIGIT}+|{ID}[ \t\n]+"-"[ \t\n]+{DIGIT}+|{ID}[ \t\n]+"*"[ \t\n]+{DIGIT}+|{ID}[ \t\n]+"/"[ \t\n]+{DIGIT}+      {
                printf( "Uma expressao : %s\n", yytext ); 
                                        return T_EXPR;
        
}
     
{ID}|Result      { printf( "An identifier: %s\n", yytext ); return T_ID;}
     
"+"|"-"|"*"|"/"   {printf( "An operator: %s\n", yytext ); return T_OPERATOR;}
     
"{"[^}\n]*"}"     /* eat up one-line comments */
     
[ \t\n]+          /* eat up whitespace */
     
.           {printf( "Unrecognized character: %s\n", yytext ); return T_OTHERS;}
 

 
%%
     
     
		
		 