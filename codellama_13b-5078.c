//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Alan Turing
// C Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

// Generate a random number between 1 and MAX_NUM
int generate_random_number() {
    return rand() % MAX_NUM + 1;
}

// Check if a number is on the bingo card
int check_bingo(int num, int *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i] == num) {
            return 1;
        }
    }
    return 0;
}

// Print the bingo card
void print_bingo_card(int *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        printf("%d\n", card[i]);
    }
}

// Check if the player has won
int check_win(int *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i] == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    // Initialize the bingo card
    int card[BINGO_SIZE] = { 0 };
    for (int i = 0; i < BINGO_SIZE; i++) {
        card[i] = generate_random_number();
    }

    // Print the bingo card
    print_bingo_card(card);

    // Draw numbers until the player wins
    int num = 0;
    while (check_win(card) == 0) {
        num = generate_random_number();
        if (check_bingo(num, card) == 1) {
            printf("Bingo! The number is: %d\n", num);
            break;
        }
    }

    // Print the final bingo card
    print_bingo_card(card);

    return 0;
}