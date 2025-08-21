//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define MOVE_SPEED 5

char board[HEIGHT][WIDTH];
int player_x = 0, player_y = 0;
int score = 0;
int game_over = 0;

void draw_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else if (board[i][j] == 2) {
                printf("O");
            } else {
                printf("_");
            }
        }
        printf("\n");
    }
}

void initialize_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void move_player(int direction) {
    switch (direction) {
        case 1: // up
            player_y -= MOVE_SPEED;
            break;
        case 2: // down
            player_y += MOVE_SPEED;
            break;
        case 3: // left
            player_x -= MOVE_SPEED;
            break;
        case 4: // right
            player_x += MOVE_SPEED;
            break;
    }
}

int main() {
    srand(time(NULL));
    initialize_board();
    int player_score = 0;
    int computer_score = 0;
    int whose_turn = 1; // 1 for player, 2 for computer

    while (!game_over) {
        draw_board();
        printf("\nPlayer's turn. Enter your move (1-4): ");
        int player_move = rand() % 4 + 1;
        move_player(player_move);

        if (board[player_y][player_x] == 2) {
            printf("\nYou hit the computer! Your score is now %d.", ++player_score);
        } else if (board[player_y][player_x] == 1) {
            printf("\nYou missed!");
        }

        if (player_score >= 5) {
            game_over = 1;
            printf("\nCongratulations! You won!");
        } else if (computer_score >= 5) {
            game_over = 1;
            printf("\nSorry, you lost!");
        }

        if (game_over) break;

        whose_turn = 2;
    }

    return 0;
}