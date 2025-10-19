#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int v;
    char d;
} Cell;

Cell cost[MAX][MAX];

void Print_LCS(int i, int j, char *X) {
    if (i == 0 || j == 0) return;
    if (cost[i][j].d == 'D') {
        Print_LCS(i-1, j-1, X);
        printf("%c", X[i-1]);
    } else if (cost[i][j].d == 'U') {
        Print_LCS(i-1, j, X);
    } else {
        Print_LCS(i, j-1, X);
    }
}

int main() {
    char X[] = "AABCBDC";
    int m = strlen(X);

    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= m; j++) {
            cost[i][j].v = 0;
            cost[i][j].d = 'H';
        }
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= m; j++) {
            if (X[i-1] == X[j-1] && i != j) {
                cost[i][j].v = cost[i-1][j-1].v + 1;
                cost[i][j].d = 'D';
            } else {
                if (cost[i-1][j].v >= cost[i][j-1].v) {
                    cost[i][j].v = cost[i-1][j].v;
                    cost[i][j].d = 'U';
                } else {
                    cost[i][j].v = cost[i][j-1].v;
                    cost[i][j].d = 'S';
                }
            }
        }
    }

    printf("Longest Repeating Subsequence length = %d\n", cost[m][m].v);
    printf("LRS = ");
    Print_LCS(m, m, X);
    printf("\n");

    return 0;
}
