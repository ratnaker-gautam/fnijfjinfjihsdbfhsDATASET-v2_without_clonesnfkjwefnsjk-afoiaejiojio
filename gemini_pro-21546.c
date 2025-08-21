//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Array of bingo numbers
int numbers[75];
// Array of player bingo cards
int cards[10][5][5];
// Array of player bingo card marks
int marks[10][5][5];

// Function to initialize the bingo numbers
void init_numbers() {
    for (int i = 0; i < 75; i++) {
        numbers[i] = i + 1;
    }
}

// Function to initialize the player bingo cards
void init_cards() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                cards[i][j][k] = 0;
                marks[i][j][k] = 0;
            }
        }
    }
}

// Function to generate a random bingo number
int get_random_number() {
    int index = rand() % 75;
    int number = numbers[index];
    numbers[index] = numbers[74];
    numbers[74] = number;
    return number;
}

// Function to mark a player's bingo card
void mark_card(int player, int number) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (cards[player][i][j] == number) {
                marks[player][i][j] = 1;
            }
        }
    }
}

// Function to check if a player has won bingo
int check_bingo(int player) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            count += marks[player][i][j];
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            count += marks[player][j][i];
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < 5; i++) {
        count1 += marks[player][i][i];
        count2 += marks[player][i][4 - i];
    }
    if (count1 == 5 || count2 == 5) {
        return 1;
    }

    return 0;
}

// Function to play the bingo game
void play_bingo() {
    init_numbers();
    init_cards();

    // Generate random bingo numbers
    int numbers_called = 0;
    while (numbers_called < 75) {
        int number = get_random_number();
        printf("Number called: %d\n", number);

        // Mark player cards
        for (int i = 0; i < 10; i++) {
            mark_card(i, number);
        }

        // Check if any player has won
        for (int i = 0; i < 10; i++) {
            if (check_bingo(i)) {
                printf("Player %d has won!\n", i + 1);
                return;
            }
        }

        numbers_called++;
    }

    // No one won
    printf("No one won.\n");
}

int main() {
    srand(time(NULL));
    play_bingo();
    return 0;
}