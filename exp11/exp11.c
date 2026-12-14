#include <stdio.h>
#include <string.h> //strlen() , strncmp()

char p[20][30], stack[100], input[100]; // input stores the converted input.
int n, top = -1, pos = 0;

void convert(char s[], char d[]) { 
    int i = 0, j = 0;
    while (s[i]) {
        if (s[i] == 'i' && s[i + 1] == 'd') {
            d[j++] = 'i';
            i += 2;
        }
        else d[j++] = s[i++];
    }
    d[j] = '\0';
}

void show(char *production) {
    printf("$");
    for (int i = 0; i <= top; i++)
        printf(stack[i] == 'i' ? "id" : "%c", stack[i]);
    printf("\t\t");

    for (int i = pos; input[i]; i++)
        printf(input[i] == 'i' ? "id" : "%c", input[i]);
    printf("$\t\t");

    if (production == NULL) printf(stack[top] == 'i' ? "SHIFT -> id\n" : "SHIFT -> %c\n", stack[top]); //shift
    else printf("REDUCE TO %c (%s)\n", production[0], production); // reduce
}

int reduce() {
    int len;
    char rhs[30];

    for (int i = 0; i < n; i++) {
        convert(p[i] + 3, rhs);
        len = strlen(rhs);

        if (len <= top + 1 && strncmp(stack + top - len + 1, rhs, len) == 0) {
            if (len == 3 && rhs[0] == rhs[2] && rhs[1] == '+' && input[pos] == '*') return 0;

            top -= len;
            stack[++top] = p[i][0];
            show(p[i]);
            return 1; //reduction happened
        }
    }
    return 0;
}

int main() {
    char temp[100];

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions:\n");
    for (int i = 0; i < n; i++)
        scanf("%s", p[i]);

    printf("\nEnter input string: ");
    scanf("%s", temp);
    convert(temp, input);

    printf("\nStack\t\tInput\t\tAction\n");
    printf("$\t\t%s$\t\t--\n", temp);

    while (input[pos]) {
        stack[++top] = input[pos++];
        show(NULL); // shift
        while (reduce());
    }
    while (reduce());

    if (top == 0 && stack[top] == p[0][0]) printf("$%c\t\t$\t\tACCEPT\n", stack[top]);
    else {
        printf("$");
        for (int i = 0; i <= top; i++)
            printf(stack[i] == 'i' ? "id" : "%c", stack[i]);
        printf("\t\t$\t\tREJECT\n");
    }
    return 0;
}