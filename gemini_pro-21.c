//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

// MAX_NUM is the maximum number that can be generated
#define MAX_NUM 75

// BINGO_SIZE is the size of the bingo card
#define BINGO_SIZE 5

// The bingo card is represented as a 2D array of integers
int bingo_card[BINGO_SIZE][BINGO_SIZE];

// Function to generate a random number between 1 and MAX_NUM
int get_random_number() {
    return rand() % MAX_NUM + 1;
}

// Function to initialize the bingo card with random numbers
void initialize_bingo_card() {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            bingo_card[i][j] = get_random_number();
        }
    }
}

// Function to print the bingo card
void print_bingo_card() {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", bingo_card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is present in the bingo card
int check_number(int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingo_card[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to play the bingo game
void play_bingo() {
    int number;
    int count = 0;
    while (count < BINGO_SIZE * BINGO_SIZE) {
        number = get_random_number();
        if (check_number(number)) {
            printf("The number %d is present in the bingo card.\n", number);
            count++;
        } else {
            printf("The number %d is not present in the bingo card.\n", number);
        }
    }
    printf("Bingo! You won the game.\n");
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the bingo card
    initialize_bingo_card();

    // Print the bingo card
    print_bingo_card();

    // Play the bingo game
    play_bingo();

    return 0;
}