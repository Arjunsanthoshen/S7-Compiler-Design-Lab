%{
#include "y.tab.h"   // DIGIT, ID, and NL.
#include <stdlib.h> // atoi()
%}

%%
[0-9]+                  { yylval = atoi(yytext); return DIGIT; }
[a-zA-Z_][a-zA-Z0-9_]*  { return ID; }
[-+*/]                  { return yytext[0]; }
\n                      { return NL; }
[ \t]+                  ;
.                       { return yytext[0]; }
%%

int yywrap(){
    return 1;
}
