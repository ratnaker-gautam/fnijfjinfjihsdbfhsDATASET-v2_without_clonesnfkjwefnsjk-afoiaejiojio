//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5 // Size of the bingo card
#define NUMBERS 75 // Total number of bingo balls

void generate_card(int card[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            card[i][j] = rand() % NUMBERS + 1; // Generate a random number between 1 and 75
        }
    }
}

void print_card(int card[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void play_bingo(int card[SIZE][SIZE], int called_numbers[NUMBERS]) {
    int i, j, match = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int num = card[i][j];
            if (num == called_numbers[match]) {
                match++;
            }
        }
    }
    if (match == NUMBERS) {
        printf("Bingo!\n");
    } else {
        printf("Not yet!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time
    int card[SIZE][SIZE];
    generate_card(card);
    printf("Your bingo card:\n");
    print_card(card);

    int called_numbers[NUMBERS];
    int i;
    for (i = 0; i < NUMBERS; i++) {
        called_numbers[i] = rand() % NUMBERS + 1; // Generate a random number between 1 and 75
    }

    play_bingo(card, called_numbers);

    return 0;
}