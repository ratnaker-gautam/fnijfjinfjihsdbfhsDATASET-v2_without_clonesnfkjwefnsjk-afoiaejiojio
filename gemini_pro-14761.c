//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_PLAYERS 4

typedef struct {
    int number;
    int marked;
} Ball;

typedef struct {
    Ball board[5][5];
} Player;

// Function to initialize the bingo game
void init_bingo(Player players[], Ball balls[]) {
    // Initialize the balls
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i].number = i + 1;
        balls[i].marked = 0;
    }

    // Initialize the players
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                players[i].board[j][k].number = 0;
                players[i].board[j][k].marked = 0;
            }
        }
    }

    // Generate random numbers for the players' boards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                int number = rand() % NUM_BALLS + 1;
                while (players[i].board[j][k].number != 0) {
                    number = rand() % NUM_BALLS + 1;
                }
                players[i].board[j][k].number = number;
            }
        }
    }
}

// Function to draw a ball
Ball draw_ball(Ball balls[]) {
    int index = rand() % NUM_BALLS;
    while (balls[index].marked == 1) {
        index = rand() % NUM_BALLS;
    }
    balls[index].marked = 1;
    return balls[index];
}

// Function to check if a player has won
int check_win(Player player, Ball ball) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (player.board[i][j].number == ball.number) {
                player.board[i][j].marked = 1;
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 5; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            if (player.board[j][i].number == ball.number) {
                player.board[j][i].marked = 1;
                count++;
            }
        }
        if (count == 5) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < 5; i++) {
        if (player.board[i][i].number == ball.number) {
            player.board[i][i].marked = 1;
            count1++;
        }
        if (player.board[i][4 - i].number == ball.number) {
            player.board[i][4 - i].marked = 1;
            count2++;
        }
    }
    if (count1 == 5 || count2 == 5) {
        return 1;
    }

    return 0;
}

// Function to print the game board
void print_board(Player player) {
    printf("---------------------\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (player.board[i][j].marked == 1) {
                printf("| X ");
            } else {
                printf("| %2d ", player.board[i][j].number);
            }
        }
        printf("|\n");
    }
    printf("---------------------\n");
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the players and balls
    Player players[NUM_PLAYERS];
    Ball balls[NUM_BALLS];
    init_bingo(players, balls);

    // Draw balls until a player wins
    int winner = -1;
    int num_balls_drawn = 0;
    while (winner == -1) {
        // Draw a ball
        Ball ball = draw_ball(balls);

        // Print the ball
        printf("Ball drawn: %d\n", ball.number);

        // Check if each player has won
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (check_win(players[i], ball)) {
                winner = i;
                break;
            }
        }

        // Increment the number of balls drawn
        num_balls_drawn++;
    }

    // Print the winning player's board
    printf("Player %d wins!\n", winner + 1);
    print_board(players[winner]);

    // Print the number of balls drawn
    printf("Number of balls drawn: %d\n", num_balls_drawn);

    return 0;
}