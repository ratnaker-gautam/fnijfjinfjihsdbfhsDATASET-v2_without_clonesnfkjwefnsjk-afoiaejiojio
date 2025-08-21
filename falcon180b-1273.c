//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 4
#define COL 4

int board[ROW][COL] = {0}; //initialize the board with zeros

void initBoard() {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            board[i][j] = rand() % 10 + 1; //generate random numbers between 1 and 10
        }
    }
}

void printBoard() {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int match(int x, int y, int turn) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            if(board[i][j] == board[x][y]) {
                if(turn % 2 == 0) { //if it's player 1's turn, swap the cards
                    swap(&board[x][y], &board[i][j]);
                }
                return 1;
            }
        }
    }
    return 0;
}

int checkWin() {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            if(board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int player = 1, turn = 1, x, y, matchFound = 0;
    int choice;
    srand(time(0));
    initBoard();
    while(1) {
        system("clear");
        printBoard();
        printf("\nPlayer %d's turn!\n", player);
        scanf("%d", &choice);
        x = choice / COL;
        y = choice % COL;
        if(board[x][y] == 0) {
            printf("Invalid move!\n");
            continue;
        }
        if(match(x, y, turn)) {
            matchFound = 1;
        } else {
            matchFound = 0;
        }
        if(matchFound) {
            printf("Match found!\n");
        } else {
            printf("No match found!\n");
        }
        if(checkWin()) {
            printf("Player %d wins!\n", player);
            break;
        }
        turn++;
        if(turn % 2 == 0) {
            player++;
        }
    }
    return 0;
}