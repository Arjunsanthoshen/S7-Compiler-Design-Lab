%{
#include <stdio.h>
int yylex();
void yyerror( char *s);
%}

%token ID NL KEYWORD

%%

stmt : ID NL      { printf("Valid Identifier\n"); }
     | KEYWORD NL { printf("Invalid Identifier, It is a Keyword\n"); }
     ;

%%

int main() {
    printf("Enter an identifier: ");
    yyparse();
    return 0;
}

void yyerror(char *s) {
    printf("Invalid Identifier\n");
}