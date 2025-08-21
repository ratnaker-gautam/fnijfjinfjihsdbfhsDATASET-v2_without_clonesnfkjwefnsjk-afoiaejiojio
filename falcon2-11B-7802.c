//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[50][50];
    srand(time(0)); // Seed random number generator
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            board[i][j] = rand() % 2 + 1; // Randomly set cell to 1 or 0
        }
    }
    
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    
    int n = 0;
    int m = 0;
    int x = 0;
    int y = 0;
    int p = 0;
    int q = 0;
    
    while (n < 50 && m < 50) {
        if (board[n][m] == 0) {
            p = n;
            q = m;
        } else if (board[n][m] == 1) {
            n++;
            m++;
        } else if (board[n][m] == 2) {
            n--;
            m--;
        } else if (board[n][m] == 3) {
            n--;
            m++;
        } else if (board[n][m] == 4) {
            n++;
            m--;
        } else if (board[n][m] == 5) {
            n++;
            m++;
            p = n;
            q = m;
        } else if (board[n][m] == 6) {
            n--;
            m--;
            p = n;
            q = m;
        } else if (board[n][m] == 7) {
            n--;
            m++;
            p = n;
            q = m;
        } else if (board[n][m] == 8) {
            n++;
            m--;
            p = n;
            q = m;
        } else {
            printf("Invalid move!\n");
        }
        if (p == 0 && q == 0) {
            n = 0;
            m = 0;
            board[p][q] = 1; // Set newly connected cell to 1
            x = 0;
            y = 0;
        } else {
            if (p > 0 && q > 0) {
                board[p][q] = 2;
                x = p - 1;
                y = q - 1;
            } else if (p < 49 && q > 0) {
                board[p][q] = 3;
                x = p + 1;
                y = q - 1;
            } else if (p < 49 && q < 49) {
                board[p][q] = 4;
                x = p + 1;
                y = q + 1;
            } else if (p > 0 && q < 49) {
                board[p][q] = 5;
                x = p - 1;
                y = q + 1;
            } else if (p > 0 && q > 0 && p < 49 && q < 49) {
                board[p][q] = 6;
                x = p - 1;
                y = q + 1;
            } else if (p < 49 && q > 0 && q < 49) {
                board[p][q] = 7;
                x = p + 1;
                y = q + 1;
            } else if (p < 49 && q > 0 && p > 0 && q < 49) {
                board[p][q] = 8;
                x = p + 1;
                y = q + 1;
            } else {
                printf("Invalid move!\n");
            }
        }
    }
    
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}