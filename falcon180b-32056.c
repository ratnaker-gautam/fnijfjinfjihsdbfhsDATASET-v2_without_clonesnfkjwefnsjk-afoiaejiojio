//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void initBoard(char board[][3], int numCards) {
    int i, j;
    for (i = 0; i < numCards / 2; i++) {
        board[i][0] = '2' + i;
        board[i][1] = 'A';
        board[i][2] = 'A';
    }
    for (i = numCards / 2; i < numCards; i++) {
        board[i][0] = '2' + i;
        board[i][1] = 'B';
        board[i][2] = 'B';
    }
}

void printBoard(char board[][3], int numCards) {
    int i, j;
    for (i = 0; i < numCards; i++) {
        for (j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void shuffleBoard(char board[][3], int numCards) {
    int i, j, k;
    for (i = 0; i < numCards; i++) {
        for (j = 0; j < 3; j++) {
            k = rand() % numCards;
            char temp = board[i][j];
            board[i][j] = board[k][j];
            board[k][j] = temp;
        }
    }
}

int main() {
    srand(time(NULL));
    int numCards = 6;
    char board[numCards][3];
    initBoard(board, numCards);
    printf("Initial board:\n");
    printBoard(board, numCards);
    shuffleBoard(board, numCards);
    printf("\nShuffled board:\n");
    printBoard(board, numCards);
    return 0;
}