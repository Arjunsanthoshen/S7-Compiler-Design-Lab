%{
#include <stdio.h>
int lines = 0, words = 0, chars = 0, endsWithNewline = 0;
%}

%%
[ \t]+          { chars += yyleng; endsWithNewline = 0; }
\n              { lines++; chars++; endsWithNewline = 1; }
[a-zA-Z0-9]+    { words++; chars += yyleng; endsWithNewline = 0; }
.               { chars++; endsWithNewline = 0; }
%%

int main(){
    printf("Enter the text (Press Ctrl+D when finished):\n");
    yylex();

    /* Count the last line if it doesn't end with a newline */
    if (chars > 0 && !endsWithNewline) lines++;

    printf("\nNumber of Lines    : %d\n", lines);
    printf("Number of Words      : %d\n", words);
    printf("Number of Characters : %d\n", chars);

    return 0;
}

int yywrap(){
    return 1;
}