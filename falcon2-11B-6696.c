//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to generate a random bingo number
int generate_bingo_number() {
    int number = 0;
    srand(time(NULL));
    number = rand() % 75;
    return number;
}

// Function to check if a bingo card is full
int is_bingo_card_full(int card[5][5]) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (card[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to update the bingo card with a new number
void update_bingo_card(int card[5][5], int number) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0;
            }
        }
    }
}

// Main function to simulate the bingo game
int main() {
    int bingo_card[5][5] = {{0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}};
    int bingo_number = generate_bingo_number();

    printf("Bingo Number: %d\n", bingo_number);

    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (bingo_card[i][j] == bingo_number) {
                printf("Bingo! Row %d, Column %d\n", i+1, j+1);
                update_bingo_card(bingo_card, bingo_number);
            }
        }
    }

    if (is_bingo_card_full(bingo_card)) {
        printf("Congratulations! You won the game!\n");
    } else {
        printf("Sorry, you didn't win this time. Try again!\n");
    }

    return 0;
}