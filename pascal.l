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
						 return T_TYPE;
                 }
     
{DIGIT}+"."{DIGIT}*        {
						 return T_TYPE;
                 }
     
if      {
	return T_IF;
        }

then    {     
	return T_THEN;
                 }

begin   {
	return T_BEGIN;
        }

end     {
	return T_END;
        }

begin[ \t\n]+end   {
	return T_BEGINEND;
}

procedure  {
		return T_PROCEDURE;
        }

function  {
		return T_FUNCTION;
        }

while   {
		return T_WHILE;
        }

do      {
		return T_DO;
        }

var     {
		return T_VAR;
        }

integer|float|char|real     {
		return T_TYPE;
        }

":="      {
		return T_ATRB;
        }

":"      {
		return T_PP;
        }

";"      {
		return T_PV;
        }

"("      {
		return T_PAREESQ;
        }

")"      {
		return T_PAREDIR;
        }

"="      {
		return T_IGUAL;
        }

{ID}">"{ID}|{ID}"<"{ID}|{DIGIT}+">"{ID}|{DIGIT}+"<"{ID}|{ID}">"{DIGIT}+|{ID}"<"{DIGIT}+      {
                        return T_EXPR;        
}

{ID}[ \t\n]+">"[ \t\n]+{ID}|{ID}[ \t\n]+"<"[ \t\n]+{ID}                 {
        return T_EXPR;
}

{DIGIT}+[ \t\n]+">"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+"<"[ \t\n]+{ID}         {
        return T_EXPR;
}

{ID}[ \t\n]+">"[ \t\n]+{DIGIT}+|{ID}[ \t\n]+"<"[ \t\n]+{DIGIT}+         {
        return T_EXPR;
}

{ID}"+"{ID}|{ID}"-"{ID}|{ID}"*"{ID}|{ID}"/"{ID}         {
        return T_EXPR;
}

{DIGIT}+"+"{ID}|{DIGIT}+"-"{ID}|{DIGIT}+"*"{ID}|{DIGIT}+"/"{ID}         {
        return T_EXPR;
}

{ID}"+"{DIGIT}+|{ID}"-"{DIGIT}+|{ID}"*"{DIGIT}+|{ID}"/"{DIGIT}+ {
        return T_EXPR;
}

{ID}[ \t\n]+"+"[ \t\n]+{ID}|{ID}[ \t\n]+"-"[ \t\n]+{ID}|{ID}[ \t\n]+"*"[ \t\n]+{ID}|{ID}[ \t\n]+"/"[ \t\n]+{ID}         {
        return T_EXPR;
}

{DIGIT}+[ \t\n]+"+"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+"-"[ \t\n]+{ID}         {
        return T_EXPR;
}
{DIGIT}+[ \t\n]+"*"[ \t\n]+{ID}|{DIGIT}+[ \t\n]+"/"[ \t\n]+{ID}         {
        return T_EXPR;
}

{ID}[ \t\n]+"+"[ \t\n]+{DIGIT}+|{ID}[ \t\n]+"-"[ \t\n]+{DIGIT}+         {
        return T_EXPR;
}
{ID}[ \t\n]+"*"[ \t\n]+{DIGIT}+|{ID}[ \t\n]+"/"[ \t\n]+{DIGIT}+         {
        return T_EXPR;
}

     
{ID}|"Result"      { return T_ID;}
     
"+"|"-"|"*"|"/"|">|"<"   {return T_OPERATOR;}
     
"{"[^}\n]*"}"     /* eat up one-line comments */
     
[ \t\n]+          /* eat up whitespace */
     
.           {printf( "Unrecognized character: %s\n", yytext ); return T_OTHERS;}
 

 
%%
     
     
		
		 
