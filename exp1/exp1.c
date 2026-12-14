#include <stdio.h>
#include <string.h> //strcmp()
#include <ctype.h>  //isalnum()

char keywords[][10] = { "int", "char", "float", "double", "if", "else", "while", "for", "return", "break", "switch"};// List of keywords
// int rows = sizeof(a) / sizeof(a[0]); if wanted to find no. of rows

int isKeyword(char str[]) {// Function to check if a word is a keyword
    for (int i = 0; i < 11; i++)
        if (strcmp(str, keywords[i]) == 0) return 1;
    return 0;
}

int main() {            
    FILE *fp = fopen("input.txt", "r");  // Open the input file
    if (fp == NULL) { printf("File not found!\n"); return 1; }
    
    char buffer[20];
    int i = 0,ch;

    while ((ch = fgetc(fp)) != EOF) { // Read the file character by character
        if (isalnum((unsigned char)ch)) buffer[i++] = ch; // Store letters and digits in the buffer
        else {// Process the buffered word
            if (i > 0) { // only if the token is keyword, ID or DIGIT
                buffer[i] = '\0';

                if (isKeyword(buffer)) printf("%s : Keyword\n", buffer);
                else if (isdigit(buffer[0])) printf("%s : Number\n", buffer);
                else printf("%s : Identifier\n", buffer);

                i = 0;   // Clear buffer
            }
            if (ch == '+' || ch == '-' || ch == '*' || ch == '/') printf("%c : Operator\n", ch);
            else if (ch == '=' || ch == '<' || ch == '>' || ch == '!') {
                int next = fgetc(fp);
                if (next == '=') printf("%c%c : Operator\n", ch, next);
                else {
                    printf("%c : Operator\n", ch);
                    if (next != EOF) ungetc(next, fp);
                }
            }
            if (ch == '(' || ch == ')' || ch == '{' || ch == '}' || ch == '[' || ch == ']' || ch == ';') printf("%c : Separator\n", ch);
        }
    }
    fclose(fp); return 0;
}