//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75
#define NUM_PLAYERS 2
#define NUM_DRAWN_NUMBERS 75

void initialize_card(int card[BINGO_SIZE][BINGO_SIZE], int player);
void print_card(int card[BINGO_SIZE][BINGO_SIZE], int player);
void draw_numbers(int drawn_numbers[NUM_DRAWN_NUMBERS]);
void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number);
int check_bingo(int card[BINGO_SIZE][BINGO_SIZE]);
void play_game();

int main() {
    srand(time(NULL)); // Seed random number generator
    play_game(); // Start the bingo game
    return 0;
}

void play_game() {
    int player_cards[NUM_PLAYERS][BINGO_SIZE][BINGO_SIZE];
    int drawn_numbers[NUM_DRAWN_NUMBERS] = { 0 };
    int num, i, j;
    int winner = -1;

    // Initialize Bingo cards for players
    for (int p = 0; p < NUM_PLAYERS; p++) {
        initialize_card(player_cards[p], p + 1);
    }

    // Draw random numbers
    draw_numbers(drawn_numbers);
    
    // Main game loop
    for (i = 0; i < NUM_DRAWN_NUMBERS; i++) {
        num = drawn_numbers[i];
        printf("\nDrawn number: %d\n", num);

        // Mark number on each player's card
        for (j = 0; j < NUM_PLAYERS; j++) {
            mark_number(player_cards[j], num);
            print_card(player_cards[j], j + 1);

            // Check for winner
            if (check_bingo(player_cards[j]) == 1) {
                winner = j + 1;
                break;
            }
        }
        
        if (winner != -1) {
            printf("Player %d wins!\n", winner);
            break;
        }
    }

    if (winner == -1) {
        printf("No one wins this game. Better luck next time!\n");
    }
}

void initialize_card(int card[BINGO_SIZE][BINGO_SIZE], int player) {
    int numbers[MAX_NUMBER] = { 0 };
    printf("Initializing card for Player %d...\n", player);
    
    // Generate unique random numbers for each column
    for (int j = 0; j < BINGO_SIZE; j++) {
        int column_start = j * 15 + 1;
        int column_end = column_start + 15;

        for (int i = 0; i < BINGO_SIZE; i++) {
            int num;
            do {
                num = rand() % (column_end - column_start) + column_start;
            } while (numbers[num - 1] != 0); // Ensure uniqueness

            numbers[num - 1] = 1; // Mark number as used
            card[i][j] = num;
        }
    }

    card[2][2] = 0; // Free space
}

void print_card(int card[BINGO_SIZE][BINGO_SIZE], int player) {
    printf("Player %d's Bingo Card:\n", player);
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf("[ X ] ");
            } else {
                printf("[%2d]  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void draw_numbers(int drawn_numbers[NUM_DRAWN_NUMBERS]) {
    for (int i = 0; i < NUM_DRAWN_NUMBERS; i++) {
        drawn_numbers[i] = i + 1; // Fill with numbers 1-75
    }
    
    // Shuffle the drawn numbers
    for (int i = 0; i < NUM_DRAWN_NUMBERS; i++) {
        int r = rand() % NUM_DRAWN_NUMBERS;
        int temp = drawn_numbers[i];
        drawn_numbers[i] = drawn_numbers[r];
        drawn_numbers[r] = temp;
    }
}

void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark number as called
            }
        }
    }
}

int check_bingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && 
             card[i][2] == 0 && card[i][3] == 0 && 
             card[i][4] == 0) || 
            (card[0][i] == 0 && card[1][i] == 0 && 
             card[2][i] == 0 && card[3][i] == 0 && 
             card[4][i] == 0)) {
            return 1; // Bingo found
        }
    }
    // Check diagonals for bingo
    if ((card[0][0] == 0 && card[1][1] == 0 && 
         card[2][2] == 0 && card[3][3] == 0 && 
         card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && 
         card[2][2] == 0 && card[3][1] == 0 && 
         card[4][0] == 0)) {
        return 1; // Bingo found
    }
    return 0; // No Bingo
}