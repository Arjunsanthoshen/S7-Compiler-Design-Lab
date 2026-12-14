#include <stdio.h>
#include <ctype.h> // isupper()

char p[20][20], first[26][256], follow[26][256];
int n, firstCount[26], followCount[26], vis[26];

void add(char set[], int *count, char ch) {
    for (int i = 0; i < *count; i++)
        if (set[i] == ch) return;
    set[(*count)++] = ch;
}

void findFirst(int nt) { //It receives the array index of a non-terminal.
    if (vis[nt]++) return;

    for (int i = 0; i < n; i++) {
        if (p[i][0] - 'A' != nt) continue; //Check whether the production belongs to our non-terminal

        char *rhs = p[i] + 3; // RHS begins at index 3, after the LHS and ->

        for (int j = 0; rhs[j]; j++) {
            if (!isupper(rhs[j])) {// terminal or #
                add(first[nt], &firstCount[nt], rhs[j]);
                break;
            }

            int rhsNT = rhs[j] - 'A', hasEps = 0;
            findFirst(rhsNT);

            for (int k = 0; k < firstCount[rhsNT]; k++)
                if (first[rhsNT][k] == '#') hasEps = 1;
                else add(first[nt], &firstCount[nt], first[rhsNT][k]);

            if (!hasEps) break;

            if (!rhs[j + 1]) add(first[nt], &firstCount[nt], '#');
        }
    }
    vis[nt] = 0;
}

void findFollow(int nt) {
    if (vis[nt]++) return;

    for (int i = 0; i < n; i++) {
        char *rhs = p[i] + 3;

        for (int j = 0; rhs[j]; j++) {
            if (rhs[j] - 'A' != nt) continue; // check if target NT is present in rhs

            int hasEps = 1;
            for (int k = j + 1; rhs[k] && hasEps; k++) {
                hasEps = 0;
            
                if (!isupper(rhs[k])) { //terminal
                    add(follow[nt], &followCount[nt], rhs[k]);
                    break;
                }
            
                int rhsNT = rhs[k] - 'A';
                for (int m = 0; m < firstCount[rhsNT]; m++) // Add FIRST of the following NT to FOLLOW, excluding epsilon.
                    if (first[rhsNT][m] == '#') hasEps = 1;
                    else add(follow[nt], &followCount[nt], first[rhsNT][m]);
            }
            int lhs = p[i][0] - 'A';
            if (hasEps && lhs != nt) {
                findFollow(lhs);
                for (int m = 0; m < followCount[lhs]; m++)
                    add(follow[nt], &followCount[nt], follow[lhs][m]);
            }
        }
    }
    vis[nt] = 0;
}

void print(char *name, char set[][256], int count[]) {
    int seen[26] = {0};

    for (int i = 0; i < n; i++) {
        int nt = p[i][0] - 'A';
        if (seen[nt]++) continue; //if already seen then skip, else make it seen

        printf("\n%s(%c) = { ", name, p[i][0]);
        for (int j = 0; j < count[nt]; j++)
            printf("%s%c", j ? ", " : "", set[nt][j]);
        printf(" }");
    }
}

int main() {
    printf("Enter no. of production rules: ");
    scanf("%d", &n);

    printf("\nEnter the production rules\n");
    for (int i = 0; i < n; i++)
        scanf("%s", p[i]); //reading production

    // Calculate FIRST
    for (int r = 0; r < 26; r++) 
        for (int i = 0; i < n; i++)
            findFirst(p[i][0] - 'A');
    print("First", first, firstCount);
    printf("\n\n-----------------------------------------------\n");

    // Calculate FOLLOW
    add(follow[p[0][0] - 'A'],&followCount[p[0][0] - 'A'], '$'); // inserting $ to start symbol
    for (int r = 0; r < 26; r++) 
        for (int i = 0; i < n; i++)
            findFollow(p[i][0] - 'A');
    print("Follow", follow, followCount);

    printf("\n"); return 0;
}