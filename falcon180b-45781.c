//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printPattern(int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if ((i + j) % 2 == 0) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int n;
    printf("Enter the size of the pattern: ");
    scanf("%d", &n);
    srand(time(NULL));
    int pattern[n][n];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            pattern[i][j] = rand() % 2;
        }
    }
    printf("Original pattern:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (pattern[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
    printf("\n");
    int count = 0;
    while (count < 10) {
        int x = rand() % n;
        int y = rand() % n;
        if (pattern[x][y] == 0) {
            pattern[x][y] = 1;
            count++;
        }
    }
    printf("Modified pattern:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (pattern[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
    return 0;
}