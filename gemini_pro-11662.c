//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BALLS_COUNT 75
#define CARDS_COUNT 4

// Bingo card
typedef struct {
    int numbers[25];
    int marked_count;
} BingoCard;

// Bingo game
typedef struct {
    int balls[BALLS_COUNT];
    BingoCard cards[CARDS_COUNT];
} BingoGame;

// Initialize the bingo game
void init_game(BingoGame *game) {
    // Initialize the balls
    for (int i = 0; i < BALLS_COUNT; i++) {
        game->balls[i] = i + 1;
    }

    // Initialize the cards
    for (int i = 0; i < CARDS_COUNT; i++) {
        for (int j = 0; j < 25; j++) {
            game->cards[i].numbers[j] = 0;
        }
        game->cards[i].marked_count = 0;
    }
}

// Generate a random number
int rand_int(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Shuffle the balls
void shuffle_balls(BingoGame *game) {
    for (int i = 0; i < BALLS_COUNT; i++) {
        int j = rand_int(i, BALLS_COUNT - 1);
        int tmp = game->balls[i];
        game->balls[i] = game->balls[j];
        game->balls[j] = tmp;
    }
}

// Generate a random bingo card
void generate_card(BingoCard *card) {
    int numbers[25] = {0};
    int count = 0;

    // Generate the numbers
    while (count < 25) {
        int number = rand_int(1, BALLS_COUNT);
        if (numbers[number - 1] == 0) {
            numbers[number - 1] = 1;
            card->numbers[count] = number;
            count++;
        }
    }
}

// Generate all bingo cards
void generate_cards(BingoGame *game) {
    for (int i = 0; i < CARDS_COUNT; i++) {
        generate_card(&game->cards[i]);
    }
}

// Mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < 25; i++) {
        if (card->numbers[i] == number) {
            card->marked_count++;
        }
    }
}

// Check if a bingo card has won
int check_winner(BingoCard *card) {
    return card->marked_count == 25;
}

// Print a bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->numbers[i * 5 + j] == 0) {
                printf("  ");
            } else {
                printf("%2d", card->numbers[i * 5 + j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Print all bingo cards
void print_cards(BingoGame *game) {
    for (int i = 0; i < CARDS_COUNT; i++) {
        printf("Card %d:\n", i + 1);
        print_card(&game->cards[i]);
    }
}

// Play the bingo game
void play_game(BingoGame *game) {
    int ball_index = 0;

    // Draw balls until a winner is found
    while (ball_index < BALLS_COUNT) {
        // Draw a ball
        int ball = game->balls[ball_index];
        printf("Ball %d drawn.\n", ball);

        // Mark the ball on each card
        for (int i = 0; i < CARDS_COUNT; i++) {
            mark_number(&game->cards[i], ball);
        }

        // Check if any card has won
        for (int i = 0; i < CARDS_COUNT; i++) {
            if (check_winner(&game->cards[i])) {
                printf("Card %d has won!\n", i + 1);
                print_card(&game->cards[i]);
                return;
            }
        }

        ball_index++;
    }

    // No winner found
    printf("No winner.\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a new bingo game
    BingoGame game;

    // Initialize the game
    init_game(&game);

    // Shuffle the balls
    shuffle_balls(&game);

    // Generate the bingo cards
    generate_cards(&game);

    // Print the bingo cards
    print_cards(&game);

    // Play the game
    play_game(&game);

    return 0;
}