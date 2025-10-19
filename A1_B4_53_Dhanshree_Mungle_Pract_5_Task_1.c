#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int v;
    char d;
} Cell;

Cell cost[MAX][MAX];

void printMatrix(char *X, char *Y, int m, int n) {
    printf("\nCost Matrix (value,direction):\n\n   ");
    for (int j = 0; j <= n; j++) {
        if (j == 0) printf("   ");
        else printf("   %c  ", Y[j-1]);
    }
    printf("\n");

    for (int i = 0; i <= m; i++) {
        if (i == 0) printf("   ");
        else printf(" %c ", X[i-1]);
        for (int j = 0; j <= n; j++) {
            printf(" %2d,%c ", cost[i][j].v, cost[i][j].d);
        }
        printf("\n");
    }
}

void backtrackLCS(char *X, int m, int n, char *lcs) {
    int i = m, j = n, idx = 0;
    char temp[MAX];
    while (i > 0 && j > 0) {
        if (cost[i][j].d == 'D') {
            temp[idx++] = X[i-1];
            i--; j--;
        } else if (cost[i][j].d == 'U') {
            i--;
        } else {
            j--;
        }
    }
    for (int k = 0; k < idx; k++) {
        lcs[k] = temp[idx-k-1];
    }
    lcs[idx] = '\0';
}

int main() {
    char X[] = "AGCCCTAAGGGCTACCTAGCTT";
    char Y[] = "GACAGCCTACAAGCGTTAGCTTG";
    int m = strlen(X);
    int n = strlen(Y);

    for (int i = 0; i <= m; i++) {
        cost[i][0].v = 0;
        cost[i][0].d = 'H';
    }
    for (int j = 0; j <= n; j++) {
        cost[0][j].v = 0;
        cost[0][j].d = 'H';
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i-1] == Y[j-1]) {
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

    printMatrix(X, Y, m, n);

    printf("\nFinal LCS length = %d\n", cost[m][n].v);

    char lcs[MAX];
    backtrackLCS(X, m, n, lcs);
    printf("LCS = %s\n", lcs);

    return 0;
}
