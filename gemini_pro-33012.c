//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_PLAYERS 4

typedef struct {
    int num;
    bool marked;
} Ball;

typedef struct {
    bool card[NUM_BALLS];
    int marked_count;
    bool bingo;
} Card;

typedef struct {
    Card cards[NUM_PLAYERS];
    Ball balls[NUM_BALLS];
    int num_balls_drawn;
} Game;

// Function prototypes
void initialize_game(Game *game);
void draw_ball(Game *game);
void mark_cards(Game *game, int ball_num);
void check_for_bingo(Game *game);
void print_game(Game *game);

int main() {
    srand(time(NULL));
    Game game;

    initialize_game(&game);

    // Main game loop
    while (!game.cards[0].bingo && !game.cards[1].bingo &&
           !game.cards[2].bingo && !game.cards[3].bingo) {
        draw_ball(&game);
        mark_cards(&game, game.balls[game.num_balls_drawn - 1].num);
        check_for_bingo(&game);
        print_game(&game);
    }

    // Determine the winner
    int winner = -1;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (game.cards[i].bingo) {
            winner = i;
            break;
        }
    }

    if (winner == -1) {
        printf("No winner!\n");
    } else {
        printf("Player %d wins!\n", winner + 1);
    }

    return 0;
}

void initialize_game(Game *game) {
    // Initialize the balls
    for (int i = 0; i < NUM_BALLS; i++) {
        game->balls[i].num = i + 1;
        game->balls[i].marked = false;
    }

    // Initialize the cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_BALLS; j++) {
            game->cards[i].card[j] = false;
        }
        game->cards[i].marked_count = 0;
        game->cards[i].bingo = false;
    }

    // Shuffle the balls
    for (int i = 0; i < NUM_BALLS; i++) {
        int rand_idx = rand() % NUM_BALLS;
        Ball temp = game->balls[i];
        game->balls[i] = game->balls[rand_idx];
        game->balls[rand_idx] = temp;
    }

    // Generate the cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_BALLS; j++) {
            int rand_num = rand() % NUM_BALLS + 1;
            if (!game->cards[i].card[rand_num - 1]) {
                game->cards[i].card[rand_num - 1] = true;
            }
        }
    }

    game->num_balls_drawn = 0;
}

void draw_ball(Game *game) {
    // Find an unmarked ball
    int ball_idx = -1;
    for (int i = 0; i < NUM_BALLS; i++) {
        if (!game->balls[i].marked) {
            ball_idx = i;
            break;
        }
    }

    // If all balls have been drawn, reset the game
    if (ball_idx == -1) {
        initialize_game(game);
        return;
    }

    // Mark the ball as drawn
    game->balls[ball_idx].marked = true;

    // Increment the number of balls drawn
    game->num_balls_drawn++;
}

void mark_cards(Game *game, int ball_num) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (game->cards[i].card[ball_num - 1]) {
            game->cards[i].marked_count++;
        }
    }
}

void check_for_bingo(Game *game) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (game->cards[i].marked_count >= 5) {
            game->cards[i].bingo = true;
        }
    }
}

void print_game(Game *game) {
    printf("Drawn balls: ");
    for (int i = 0; i < game->num_balls_drawn; i++) {
        printf("%d ", game->balls[i].num);
    }
    printf("\n");

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d card:\n", i + 1);
        for (int j = 0; j < NUM_BALLS; j++) {
            if (game->cards[i].card[j]) {
                printf("%d ", j + 1);
            } else {
                printf("  ");
            }
            if ((j + 1) % 5 == 0) {
                printf("\n");
            }
        }
    }
}