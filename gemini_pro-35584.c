//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BINGO_SIZE 5
#define MAX_BINGO_NUMBERS 75

// Bingo card structure
typedef struct bingo_card {
    int numbers[MAX_BINGO_SIZE][MAX_BINGO_SIZE];
    int marked[MAX_BINGO_SIZE][MAX_BINGO_SIZE];
} bingo_card;

// Bingo game structure
typedef struct bingo_game {
    int numbers[MAX_BINGO_NUMBERS];
    int drawn_numbers[MAX_BINGO_NUMBERS];
    int drawn_count;
    bingo_card cards[MAX_BINGO_SIZE];
    int card_count;
} bingo_game;

// Initialize a bingo card with random numbers
void init_bingo_card(bingo_card *card) {
    int i, j;
    int numbers[MAX_BINGO_NUMBERS];
    for (i = 0; i < MAX_BINGO_NUMBERS; i++) {
        numbers[i] = i + 1;
    }
    for (i = 0; i < MAX_BINGO_SIZE; i++) {
        for (j = 0; j < MAX_BINGO_SIZE; j++) {
            int index = rand() % (MAX_BINGO_NUMBERS - i);
            card->numbers[i][j] = numbers[index];
            numbers[index] = numbers[MAX_BINGO_NUMBERS - i - 1];
        }
    }
}

// Initialize a bingo game with random numbers
void init_bingo_game(bingo_game *game) {
    int i;
    for (i = 0; i < MAX_BINGO_NUMBERS; i++) {
        game->numbers[i] = i + 1;
    }
    game->drawn_count = 0;
    game->card_count = 0;
}

// Draw a random number from the bingo game
int draw_number(bingo_game *game) {
    if (game->drawn_count == MAX_BINGO_NUMBERS) {
        return -1;
    }
    int index = rand() % (MAX_BINGO_NUMBERS - game->drawn_count);
    int number = game->numbers[index];
    game->numbers[index] = game->numbers[MAX_BINGO_NUMBERS - game->drawn_count - 1];
    game->drawn_numbers[game->drawn_count++] = number;
    return number;
}

// Mark a number on a bingo card
void mark_number(bingo_card *card, int number) {
    int i, j;
    for (i = 0; i < MAX_BINGO_SIZE; i++) {
        for (j = 0; j < MAX_BINGO_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Check if a bingo card has a winning combination
int check_bingo(bingo_card *card) {
    int i, j;
    // Check rows
    for (i = 0; i < MAX_BINGO_SIZE; i++) {
        int count = 0;
        for (j = 0; j < MAX_BINGO_SIZE; j++) {
            count += card->marked[i][j];
        }
        if (count == MAX_BINGO_SIZE) {
            return 1;
        }
    }
    // Check columns
    for (i = 0; i < MAX_BINGO_SIZE; i++) {
        int count = 0;
        for (j = 0; j < MAX_BINGO_SIZE; j++) {
            count += card->marked[j][i];
        }
        if (count == MAX_BINGO_SIZE) {
            return 1;
        }
    }
    // Check diagonals
    int count = 0;
    for (i = 0; i < MAX_BINGO_SIZE; i++) {
        count += card->marked[i][i];
    }
    if (count == MAX_BINGO_SIZE) {
        return 1;
    }
    count = 0;
    for (i = 0; i < MAX_BINGO_SIZE; i++) {
        count += card->marked[i][MAX_BINGO_SIZE - i - 1];
    }
    if (count == MAX_BINGO_SIZE) {
        return 1;
    }
    return 0;
}

// Play a bingo game
void play_bingo(bingo_game *game) {
    int number;
    while ((number = draw_number(game)) != -1) {
        printf("Number drawn: %d\n", number);
        for (int i = 0; i < game->card_count; i++) {
            mark_number(&game->cards[i], number);
            if (check_bingo(&game->cards[i])) {
                printf("Bingo!\n");
                return;
            }
        }
    }
    printf("No winner!\n");
}

int main() {
    srand(time(NULL));
    bingo_game game;
    init_bingo_game(&game);
    for (int i = 0; i < MAX_BINGO_SIZE; i++) {
        bingo_card card;
        init_bingo_card(&card);
        game.cards[i] = card;
        game.card_count++;
    }
    play_bingo(&game);
    return 0;
}