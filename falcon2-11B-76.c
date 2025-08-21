//Falcon2-11B DATASET v1.0 Category: Chess engine ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265359

// Function to check if a given position is a checkmate or not
int isCheckmate(char *board, char color) {
    char *kingPos = strstr(board, "K");
    if (kingPos == NULL) {
        return 1;
    }
    char *kingPosArr[2];
    kingPosArr[0] = kingPos;
    kingPosArr[1] = NULL;
    char *pos;
    int i = 0;
    while ((pos = strstr(kingPosArr[i], "Q"))!= NULL) {
        if (strstr(pos, "Q") == NULL) {
            return 1;
        }
        i++;
    }
    return 0;
}

// Function to check if a given position is a draw or not
int isDraw(char *board) {
    int numPieces = 0;
    char *pos;
    while ((pos = strstr(board, "P"))!= NULL) {
        numPieces++;
    }
    return numPieces == 8;
}

int main() {
    char board[1000];
    char color = 'b';
    int i = 0;
    while (i < 1000) {
        board[i] = 'b';
        i++;
    }
    board[i++] = 'Q';
    board[i++] = 'Q';
    board[i++] = 'P';
    board[i++] = 'P';
    board[i++] = 'K';
    board[i++] = 'R';
    board[i++] = 'B';
    board[i++] = 'N';
    board[i++] = 'B';
    board[i++] = 'R';
    board[i++] = 'K';
    board[i++] = 'P';
    board[i++] = 'P';
    board[i++] = 'Q';
    board[i++] = 'Q';
    if (isCheckmate(board, color) == 1) {
        printf("Checkmate!\n");
    } else if (isDraw(board) == 1) {
        printf("Draw!\n");
    } else {
        printf("Game not over yet!\n");
    }
    return 0;
}