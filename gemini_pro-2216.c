//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The great detective's tools
#define NUM_BALLS 75
#define NUM_CARDS 25
#define NUM_ROWS 5
#define NUM_COLS 5
#define BINGO_WIN 5

// A structure to represent a bingo card
typedef struct {
    int numbers[NUM_ROWS][NUM_COLS];
    int marked[NUM_ROWS][NUM_COLS];
} BingoCard;

// A structure to represent the bingo game
typedef struct {
    int balls[NUM_BALLS];
    BingoCard cards[NUM_CARDS];
    int num_balls_drawn;
    int winner_found;
    int winning_card;
} BingoGame;

// Prototypes for the bingo game functions
void initialize_bingo_game(BingoGame *game);
void draw_ball(BingoGame *game);
void mark_cards(BingoGame *game);
int check_for_winner(BingoGame *game);
void print_winning_card(BingoGame *game);

// The main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the bingo game
    BingoGame game;
    initialize_bingo_game(&game);

    // Draw balls until a winner is found
    while (!game.winner_found) {
        draw_ball(&game);
        mark_cards(&game);
        game.winner_found = check_for_winner(&game);
    }

    // Print the winning card
    print_winning_card(&game);

    return 0;
}

// Initializes the bingo game
void initialize_bingo_game(BingoGame *game) {
    // Initialize the balls
    for (int i = 0; i < NUM_BALLS; i++) {
        game->balls[i] = i + 1;
    }

    // Initialize the cards
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                game->cards[i].numbers[j][k] = 0;
                game->cards[i].marked[j][k] = 0;
            }
        }
    }

    // Shuffle the balls
    for (int i = 0; i < NUM_BALLS; i++) {
        int r = rand() % NUM_BALLS;
        int temp = game->balls[i];
        game->balls[i] = game->balls[r];
        game->balls[r] = temp;
    }

    // Generate the cards
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                int number = rand() % NUM_BALLS + 1;
                while (game->cards[i].numbers[j][k] == 0) {
                    if (number == game->balls[i]) {
                        number = rand() % NUM_BALLS + 1;
                    } else {
                        game->cards[i].numbers[j][k] = number;
                    }
                }
            }
        }
    }

    // Initialize the other game variables
    game->num_balls_drawn = 0;
    game->winner_found = 0;
    game->winning_card = -1;
}

// Draws a ball from the bingo game
void draw_ball(BingoGame *game) {
    // Get the next ball
    int ball = game->balls[game->num_balls_drawn];

    // Increment the number of balls drawn
    game->num_balls_drawn++;

    // Print the ball
    printf("Ball drawn: %d\n", ball);
}

// Marks the cards with the drawn ball
void mark_cards(BingoGame *game) {
    // Get the drawn ball
    int ball = game->balls[game->num_balls_drawn - 1];

    // Mark the cards
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_ROWS; j++) {
            for (int k = 0; k < NUM_COLS; k++) {
                if (game->cards[i].numbers[j][k] == ball) {
                    game->cards[i].marked[j][k] = 1;
                }
            }
        }
    }
}

// Checks for a winner in the bingo game
int check_for_winner(BingoGame *game) {
    // Check each card for a winner
    for (int i = 0; i < NUM_CARDS; i++) {
        // Check each row for a winner
        for (int j = 0; j < NUM_ROWS; j++) {
            int count = 0;
            for (int k = 0; k < NUM_COLS; k++) {
                if (game->cards[i].marked[j][k]) {
                    count++;
                }
            }
            if (count == BINGO_WIN) {
                game->winner_found = 1;
                game->winning_card = i;
                return 1;
            }
        }

        // Check each column for a winner
        for (int j = 0; j < NUM_COLS; j++) {
            int count = 0;
            for (int k = 0; k < NUM_ROWS; k++) {
                if (game->cards[i].marked[k][j]) {
                    count++;
                }
            }
            if (count == BINGO_WIN) {
                game->winner_found = 1;
                game->winning_card = i;
                return 1;
            }
        }

        // Check each diagonal for a winner
        int count1 = 0;
        for (int j = 0; j < NUM_ROWS; j++) {
            if (game->cards[i].marked[j][j]) {
                count1++;
            }
        }
        if (count1 == BINGO_WIN) {
            game->winner_found = 1;
            game->winning_card = i;
            return 1;
        }

        int count2 = 0;
        for (int j = 0; j < NUM_ROWS; j++) {
            if (game->cards[i].marked[j][4 - j]) {
                count2++;
            }
        }
        if (count2 == BINGO_WIN) {
            game->winner_found = 1;
            game->winning_card = i;
            return 1;
        }
    }

    // No winner yet
    return 0;
}

// Prints the winning card
void print_winning_card(BingoGame *game) {
    // Get the winning card
    BingoCard winning_card = game->cards[game->winning_card];

    // Print the card
    printf("Winning card:\n");
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%2d ", winning_card.numbers[i][j]);
        }
        printf("\n");
    }
}