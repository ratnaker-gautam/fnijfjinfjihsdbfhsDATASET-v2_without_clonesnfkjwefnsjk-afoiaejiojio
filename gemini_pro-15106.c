//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_NUMBERS 75

typedef struct {
    int numbers[NUM_ROWS][NUM_COLS];
    int marked[NUM_ROWS][NUM_COLS];
} BingoCard;

typedef struct {
    BingoCard card;
    int score;
} Player;

void generate_numbers(int numbers[], int num_numbers) {
    for (int i = 0; i < num_numbers; i++) {
        numbers[i] = i + 1;
    }

    for (int i = 0; i < num_numbers; i++) {
        int r = rand() % num_numbers;
        int temp = numbers[i];
        numbers[i] = numbers[r];
        numbers[r] = temp;
    }
}

void generate_card(BingoCard *card) {
    int numbers[NUM_NUMBERS];
    generate_numbers(numbers, NUM_NUMBERS);

    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card->numbers[i][j] = numbers[i * NUM_COLS + j];
            card->marked[i][j] = 0;
        }
    }
}

void print_card(BingoCard *card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

int check_for_bingo(BingoCard *card) {
    int bingo = 1;

    // Check rows
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (!card->marked[i][j]) {
                bingo = 0;
                break;
            }
        }
        if (bingo) {
            return bingo;
        }
    }

    // Check columns
    for (int j = 0; j < NUM_COLS; j++) {
        for (int i = 0; i < NUM_ROWS; i++) {
            if (!card->marked[i][j]) {
                bingo = 0;
                break;
            }
        }
        if (bingo) {
            return bingo;
        }
    }

    // Check diagonals
    for (int i = 0; i < NUM_ROWS; i++) {
        if (!card->marked[i][i]) {
            bingo = 0;
            break;
        }
    }
    if (bingo) {
        return bingo;
    }

    for (int i = 0; i < NUM_ROWS; i++) {
        if (!card->marked[i][NUM_COLS - i - 1]) {
            bingo = 0;
            break;
        }
    }
    if (bingo) {
        return bingo;
    }

    return bingo;
}

int main() {
    srand(time(NULL));

    Player players[NUM_PLAYERS];

    // Generate cards for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        generate_card(&players[i].card);
    }

    // Print the cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's card:\n", i + 1);
        print_card(&players[i].card);
        printf("\n");
    }

    // Generate numbers
    int numbers[NUM_NUMBERS];
    generate_numbers(numbers, NUM_NUMBERS);

    // Play the game
    int game_over = 0;
    int number_index = 0;
    while (!game_over) {
        // Draw a number
        int number = numbers[number_index];
        number_index++;

        // Mark the number on each player's card
        for (int i = 0; i < NUM_PLAYERS; i++) {
            for (int j = 0; j < NUM_ROWS; j++) {
                for (int k = 0; k < NUM_COLS; k++) {
                    if (players[i].card.numbers[j][k] == number) {
                        players[i].card.marked[j][k] = 1;
                    }
                }
            }
        }

        // Check for bingo
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (check_for_bingo(&players[i].card)) {
                players[i].score++;
                printf("Player %d has bingo! Score: %d\n", i + 1, players[i].score);
                if (players[i].score >= 5) {
                    game_over = 1;
                    printf("Player %d wins the game!\n", i + 1);
                }
            }
        }
    }

    return 0;
}