//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75
#define BINGO_WIN_CONDITIONS 12

typedef struct bingo_card {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} bingo_card;

typedef struct bingo_game {
    int numbers[BINGO_NUMBERS];
    int drawn_numbers[BINGO_NUMBERS];
    int drawn_count;
    bingo_card cards[100];
    int card_count;
    int winner_card_index;
} bingo_game;

void print_card(bingo_card *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

void print_game(bingo_game *game) {
    printf("Drawn numbers: ");
    for (int i = 0; i < game->drawn_count; i++) {
        printf("%2d ", game->drawn_numbers[i]);
    }
    printf("\n");

    printf("Cards:\n");
    for (int i = 0; i < game->card_count; i++) {
        printf("Card %d:\n", i + 1);
        print_card(&game->cards[i]);
    }
}

int check_win_condition(bingo_card *card, int win_condition) {
    int count = 0;
    switch (win_condition) {
        case 0:  // Horizontal top row
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[0][i];
            }
            break;
        case 1:  // Horizontal middle row
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[1][i];
            }
            break;
        case 2:  // Horizontal bottom row
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[2][i];
            }
            break;
        case 3:  // Vertical left column
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[i][0];
            }
            break;
        case 4:  // Vertical middle column
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[i][1];
            }
            break;
        case 5:  // Vertical right column
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[i][2];
            }
            break;
        case 6:  // Diagonal top left to bottom right
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[i][i];
            }
            break;
        case 7:  // Diagonal top right to bottom left
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[i][2 - i];
            }
            break;
        case 8:  // Four corners
            count += card->marked[0][0] + card->marked[0][2] + card->marked[2][0] + card->marked[2][2];
            break;
        case 9:  // Middle square
            count += card->marked[1][1];
            break;
        case 10:  // Outside square
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[i][i];
                count += card->marked[i][2 - i];
            }
            break;
        case 11:  // Inside square
            for (int i = 0; i < BINGO_SIZE; i++) {
                count += card->marked[i][1];
                count += card->marked[1][i];
                count -= card->marked[1][1];
            }
            break;
    }

    return count == BINGO_SIZE;
}

int check_winner(bingo_game *game) {
    for (int i = 0; i < game->card_count; i++) {
        for (int j = 0; j < BINGO_WIN_CONDITIONS; j++) {
            if (check_win_condition(&game->cards[i], j)) {
                game->winner_card_index = i;
                return 1;
            }
        }
    }

    return 0;
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create bingo game
    bingo_game game;
    game.drawn_count = 0;
    game.winner_card_index = -1;
    game.card_count = 0;

    // Generate bingo numbers
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        game.numbers[i] = i + 1;
    }

    // Generate bingo cards
    for (int i = 0; i < 100; i++) {
        // Generate unique numbers for each card
        int unique_numbers[BINGO_NUMBERS];
        memcpy(unique_numbers, game.numbers, sizeof(int) * BINGO_NUMBERS);
        for (int j = 0; j < BINGO_NUMBERS; j++) {
            int r = rand() % (BINGO_NUMBERS - j);
            int temp = unique_numbers[j];
            unique_numbers[j] = unique_numbers[r];
            unique_numbers[r] = temp;
        }

        // Create card
        bingo_card card;
        for (int j = 0; j < BINGO_SIZE; j++) {
            for (int k = 0; k < BINGO_SIZE; k++) {
                card.numbers[j][k] = unique_numbers[j * BINGO_SIZE + k];
                card.marked[j][k] = 0;
            }
        }

        // Add card to game
        game.cards[i] = card;
        game.card_count++;
    }

    // Play game
    int drawn_number;
    while (!check_winner(&game) && game.drawn_count < BINGO_NUMBERS) {
        // Draw a random number
        drawn_number = game.numbers[rand() % (BINGO_NUMBERS - game.drawn_count)];

        // Mark drawn number on cards
        for (int i = 0; i < game.card_count; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                for (int k = 0; k < BINGO_SIZE; k++) {
                    if (game.cards[i].numbers[j][k] == drawn_number) {
                        game.cards[i].marked[j][k] = 1;
                    }
                }
            }
        }

        // Add drawn number to drawn numbers list
        game.drawn_numbers[game.drawn_count++] = drawn_number;
    }

    // Print game results
    printf("Game results:\n");
    if (game.winner_card_index != -1) {
        printf("Winner: Card %d\n", game.winner_card_index + 1);
        print_card(&game.cards[game.winner_card_index]);
    } else {
        printf("No winner\n");
    }
    print_game(&game);

    return 0;
}