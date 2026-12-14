#include <stdio.h>
#include <string.h> //strchr
char e[50], t = 'Z';

void generate(char *ops) {
    int i, n, found;

    while (1) {
        n = strlen(e);
        found = 0;
        for (i = 1; i < n - 1; i++) {
            if (strchr(ops, e[i])) {//Checks whether e[i] exists in the ops string. and dec t //Z → Y → X → W 
                printf("\t\t%c := %c%c%c\n", t, e[i-1], e[i], e[i+1]);

                e[i-1] = t--; // Replaces the left operand with the temporary variable.
                memmove(&e[i], &e[i+2], n-i-1);  //memmove(destination, source, number_of_bytes);

                found = 1; // indicates an operator was processed.
                break;
            }
        }
        if (!found) break;
    }
}

int main() {
    printf("\t\tINTERMEDIATE CODE GENERATION\n\n");
    printf("Enter the Expression: ");
    scanf("%s", e);

    char *p = strrchr(e, ':');
    if (p) memmove(e, p+1, strlen(p+1)+1);

    printf("The intermediate code:\n");
    generate("*/");
    generate("+-");

    return 0;
}