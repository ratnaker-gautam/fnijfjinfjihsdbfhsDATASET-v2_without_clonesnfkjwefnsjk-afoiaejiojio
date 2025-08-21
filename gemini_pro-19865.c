//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo card size
#define CARD_SIZE 5

// Define the Bingo card numbers
int card_numbers[CARD_SIZE][CARD_SIZE] = {
    {1, 2, 3, 4, 5},
    {6, 7, 8, 9, 10},
    {11, 12, 13, 14, 15},
    {16, 17, 18, 19, 20},
    {21, 22, 23, 24, 25}
};

// Define the Bingo card marks
int card_marks[CARD_SIZE][CARD_SIZE] = {
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0}
};

// Function to print the Bingo card
void print_card(int card_numbers[CARD_SIZE][CARD_SIZE], int card_marks[CARD_SIZE][CARD_SIZE]) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card_marks[i][j] == 0) {
                printf("%2d ", card_numbers[i][j]);
            } else {
                printf("XX ");
            }
        }
        printf("\n");
    }
}

// Function to get a random Bingo number
int get_random_number() {
    return rand() % 25 + 1;
}

// Function to check if a Bingo number is on the card
int is_number_on_card(int number, int card_numbers[CARD_SIZE][CARD_SIZE]) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card_numbers[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to mark a Bingo number on the card
void mark_number_on_card(int number, int card_numbers[CARD_SIZE][CARD_SIZE], int card_marks[CARD_SIZE][CARD_SIZE]) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card_numbers[i][j] == number) {
                card_marks[i][j] = 1;
            }
        }
    }
}

// Function to check if there is a Bingo
int is_bingo(int card_marks[CARD_SIZE][CARD_SIZE]) {
    // Check rows
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            count += card_marks[i][j];
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            count += card_marks[j][i];
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count_diagonal1 = 0;
    int count_diagonal2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        count_diagonal1 += card_marks[i][i];
        count_diagonal2 += card_marks[i][CARD_SIZE - i - 1];
    }
    if (count_diagonal1 == CARD_SIZE || count_diagonal2 == CARD_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Print the Bingo card
    printf("Your Bingo card:\n");
    print_card(card_numbers, card_marks);

    // Get the Bingo numbers
    int bingo_numbers[25];
    for (int i = 0; i < 25; i++) {
        int number = get_random_number();
        while (is_number_on_card(number, bingo_numbers)) {
            number = get_random_number();
        }
        bingo_numbers[i] = number;
    }

    // Play the Bingo game
    int bingo = 0;
    for (int i = 0; i < 25; i++) {
        int number = bingo_numbers[i];
        printf("Bingo number: %d\n", number);
        mark_number_on_card(number, card_numbers, card_marks);
        print_card(card_numbers, card_marks);
        if (is_bingo(card_marks)) {
            bingo = 1;
            break;
        }
    }

    // Print the result
    if (bingo) {
        printf("You won!\n");
    } else {
        printf("You lost!\n");
    }

    return 0;
}