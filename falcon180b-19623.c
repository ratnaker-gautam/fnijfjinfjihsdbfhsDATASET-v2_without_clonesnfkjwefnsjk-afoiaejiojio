//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a bingo card
void print_card(int card[MAX_CARDS]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        printf("%d ", card[i]);
        if (i % 5 == 4) {
            printf("\n");
        }
    }
}

// Function to mark a number on a bingo card
void mark_card(int card[MAX_CARDS], int num) {
    for (int i = 0; i < MAX_CARDS; i++) {
        if (card[i] == num) {
            card[i] = -1; // Mark the number as -1 to indicate it has been called
        }
    }
}

// Function to check if a bingo card has won
int check_win(int card[MAX_CARDS]) {
    for (int i = 0; i < MAX_CARDS; i++) {
        if (card[i]!= -1) {
            return 0; // Card has not won if there are unmarked numbers
        }
    }
    return 1; // Card has won if all numbers have been marked
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Generate a random bingo card
    int card[MAX_CARDS];
    for (int i = 0; i < MAX_CARDS; i++) {
        card[i] = rand_int(1, 75); // Generate a random number between 1 and 75 (inclusive)
        printf("%d ", card[i]); // Print the number
        if (i % 5 == 4) {
            printf("\n"); // Move to the next line after every 5 numbers
        }
    }

    // Generate random bingo numbers
    int num;
    while (1) {
        num = rand_int(1, 75); // Generate a random number between 1 and 75 (inclusive)
        if (num!= -1) { // Check if the number has already been called
            printf("Bingo number: %d\n", num); // Print the bingo number
            mark_card(card, num); // Mark the number on the bingo card
            if (check_win(card)) { // Check if the bingo card has won
                printf("Bingo! You win!\n"); // Print a message if the card has won
                break; // Exit the loop if the card has won
            }
        }
    }

    return 0;
}