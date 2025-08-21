//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define N (SIZE*SIZE)

char board[SIZE][SIZE];
int solution[N];
int count = 0;

void printBoard() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void generateBoard() {
    int i, j, k;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            board[i][j] = 0;
        }
    }
    srand(time(NULL));
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            k = rand() % SIZE;
            board[i][j] = k+1;
            solution[count++] = k+1;
        }
    }
}

void solve() {
    int i, j, k, l;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            k = 0;
            l = 0;
            while(board[i][j] && (k < SIZE || l < SIZE)) {
                if(i+k < SIZE && board[i+k][j] == board[i][j]) {
                    k++;
                } else if(j+l < SIZE && board[i][j+l] == board[i][j]) {
                    l++;
                } else {
                    board[i][j] = 0;
                    return;
                }
            }
        }
    }
    for(int x=0; x<N; x++) {
        board[x/SIZE][x%SIZE] = solution[x];
    }
    printf("Solution:\n");
    printBoard();
}

int main() {
    generateBoard();
    solve();
    return 0;
}