#include <stdio.h>
int main() {
    char op, a[20], b[20], c[20], *instruction;

    FILE *in = fopen("input.txt", "r"), *out = fopen("output.txt", "w");
    if (!in || !out) { printf("File error!\n"); return 1; }

    while (fscanf(in, " %c %s %s %s", &op, a, b, c) == 4) {
        switch (op) {
            case '+': instruction = "ADD"; break;
            case '-': instruction = "SUB"; break;
            case '*': instruction = "MUL"; break;
            case '/': instruction = "DIV"; break;
            case '=':
                fprintf(out, "MOV R0,%s\nMOV %s,R0\n", a, c);
                continue;
            default: continue;
        }
        fprintf(out, "MOV R0,%s\n", a);
        fprintf(out, "%s R0,%s\n", instruction, b);
        fprintf(out, "MOV %s,R0\n", c);
    }   
    printf("Target code generated in output.txt\n");
    fclose(in); fclose(out); return 0;
}