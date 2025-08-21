//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5 // size of the bingo card

void print_bingo_card(int card[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void generate_bingo_card(int card[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

int check_row(int card[SIZE][SIZE], int row) {
    int i;
    for(i=0; i<SIZE; i++) {
        if(card[row][i]!= card[row][0]) {
            return 0;
        }
    }
    return 1;
}

int check_col(int card[SIZE][SIZE], int col) {
    int i;
    for(i=0; i<SIZE; i++) {
        if(card[i][col]!= card[0][col]) {
            return 0;
        }
    }
    return 1;
}

int check_diag(int card[SIZE][SIZE]) {
    int i;
    for(i=0; i<SIZE; i++) {
        if(card[i][i]!= card[0][0]) {
            return 0;
        }
    }
    return 1;
}

int check_win(int card[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        if(check_row(card, i)) {
            return 1;
        }
    }
    for(i=0; i<SIZE; i++) {
        if(check_col(card, i)) {
            return 1;
        }
    }
    if(check_diag(card)) {
        return 1;
    }
    return 0;
}

int main() {
    int card[SIZE][SIZE];
    int i, j, win;
    srand(time(0));
    generate_bingo_card(card);
    print_bingo_card(card);
    win = check_win(card);
    if(win) {
        printf("Bingo!\n");
    } else {
        printf("No bingo.\n");
    }
    return 0;
}