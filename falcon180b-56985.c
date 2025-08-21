//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a bingo card
void print_card(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a card has won
int check_win(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        if (card[i][0] == card[i][1] && card[i][1] == card[i][2] && card[i][2] == card[i][3] && card[i][3] == card[i][4]) {
            return 1;
        }
        if (card[0][i] == card[1][i] && card[1][i] == card[2][i] && card[2][i] == card[3][i] && card[3][i] == card[4][i]) {
            return 1;
        }
    }
    if (card[0][0] == card[1][1] && card[1][1] == card[2][2] && card[2][2] == card[3][3] && card[3][3] == card[4][4]) {
        return 1;
    }
    if (card[0][4] == card[1][3] && card[1][3] == card[2][2] && card[2][2] == card[3][1] && card[3][1] == card[4][0]) {
        return 1;
    }
    return 0;
}

// Function to generate a random bingo card
void generate_card(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card[i][j] = rand_int(1, 15);
        }
    }
}

int main() {
    srand(time(NULL));
    int card[5][5];
    generate_card(card);
    print_card(card);
    int win = check_win(card);
    if (win) {
        printf("You win!\n");
    } else {
        printf("Sorry, you lose.\n");
    }
    return 0;
}