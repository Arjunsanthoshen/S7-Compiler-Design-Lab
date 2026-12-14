%{
#include <stdio.h>
#include <stdlib.h> //exit(0)
int hasID = 0;
int yylex(void);
void yyerror(char *s);
%}

%token DIGIT ID NL

%right '='
%left '+' '-'
%left '*' '/'

%%
stmt : exp NL {
          printf("Valid Expression\n");
          if (!hasID) printf("Result = %d\n", $1);
          exit(0);
      }
     | ID '=' exp NL {
          printf("Valid Expression\n");
          exit(0);
      }
     ;

exp  : exp '+' exp { $$ = $1 + $3; }
     | exp '-' exp { $$ = $1 - $3; }
     | exp '*' exp { $$ = $1 * $3; }
     | exp '/' exp { $$ = $1 / $3; }
     | '(' exp ')' { $$ = $2; }
     | DIGIT       { $$ = $1; }
     | ID          { hasID = 1; $$ = 0; }
     ;
%%

void yyerror(char *s) {
    printf("%s\n", s);
}

int main(void) {
    printf("Enter Expression: ");
    yyparse();
    return 0;
}