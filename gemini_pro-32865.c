//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of players
#define NUM_PLAYERS 4

// Maximum number of balls to draw
#define MAX_BALLS 75

// Bingo card
typedef struct {
    int numbers[CARD_WIDTH][CARD_HEIGHT];
    int marked[CARD_WIDTH][CARD_HEIGHT];
} BingoCard;

// Player
typedef struct {
    BingoCard card;
    int score;
} Player;

// Ball
typedef struct {
    int number;
    int drawn;
} Ball;

// Initialize a bingo card
void init_card(BingoCard *card) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card->numbers[i][j] = 0;
            card->marked[i][j] = 0;
        }
    }
}

// Generate a random number between min and max
int rand_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Generate a random bingo card
void generate_card(BingoCard *card) {
    init_card(card);

    // Generate random numbers for each cell
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            int number = rand_range(1, 90);

            // Make sure the number is not already on the card
            while (card->numbers[i][j] != 0) {
                number = rand_range(1, 90);
            }

            card->numbers[i][j] = number;
        }
    }
}

// Print a bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Initialize a player
void init_player(Player *player) {
    generate_card(&player->card);
    player->score = 0;
}

// Mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Check if a player has won
int check_win(BingoCard *card) {
    // Check rows
    for (int i = 0; i < CARD_WIDTH; i++) {
        int count = 0;
        for (int j = 0; j < CARD_HEIGHT; j++) {
            if (card->marked[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_WIDTH) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < CARD_HEIGHT; i++) {
        int count = 0;
        for (int j = 0; j < CARD_WIDTH; j++) {
            if (card->marked[j][i] == 1) {
                count++;
            }
        }
        if (count == CARD_HEIGHT) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
        if (card->marked[i][i] == 1) {
            count1++;
        }
        if (card->marked[i][CARD_WIDTH - i - 1] == 1) {
            count2++;
        }
    }
    if (count1 == CARD_WIDTH || count2 == CARD_WIDTH) {
        return 1;
    }

    return 0;
}

// Initialize a ball
void init_ball(Ball *ball) {
    ball->number = 0;
    ball->drawn = 0;
}

// Draw a ball
int draw_ball(Ball *balls, int num_balls) {
    int ball_number = rand_range(1, num_balls);

    // Make sure the ball has not been drawn already
    while (balls[ball_number - 1].drawn == 1) {
        ball_number = rand_range(1, num_balls);
    }

    balls[ball_number - 1].drawn = 1;
    return ball_number;
}

// Play a round of bingo
void play_round(Player *players, Ball *balls, int num_balls) {
    int ball_number;
    int winner = 0;

    // Draw balls until a winner is found
    while (winner == 0) {
        ball_number = draw_ball(balls, num_balls);
        printf("Ball %d drawn!\n", ball_number);

        // Mark the number on each player's card
        for (int i = 0; i < NUM_PLAYERS; i++) {
            mark_number(&players[i].card, ball_number);
        }

        // Check if any player has won
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (check_win(&players[i].card)) {
                winner = i + 1;
                players[i].score++;
                break;
            }
        }
    }

    // Announce the winner
    printf("Player %d wins!\n", winner);
}

// Play a game of bingo
void play_game() {
    // Initialize players
    Player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        init_player(&players[i]);
    }

    // Initialize balls
    Ball balls[MAX_BALLS];
    for (int i = 0; i < MAX_BALLS; i++) {
        init_ball(&balls[i]);
    }

    // Play rounds until a player reaches the winning score
    int winning_score = 3;
    while (players[0].score < winning_score && players[1].score < winning_score && players[2].score < winning_score && players[3].score < winning_score) {
        play_round(players, balls, MAX_BALLS);
    }

    // Announce the game winner
    int winner = 0;
    int max_score = 0;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (players[i].score > max_score) {
            winner = i + 1;
            max_score = players[i].score;
        }
    }
    printf("Player %d wins the game with a score of %d!\n", winner, max_score);
}

// Main function
int main() {
    srand(time(NULL));
    play_game();
    return 0;
}