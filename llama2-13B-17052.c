//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent the game board
typedef struct {
    char board[WIDTH][HEIGHT];
    int score;
} game_t;

// Function to print the game board
void print_board(game_t *game) {
    int i, j;
    printf("    A B C D E F G H\n");
    for (i = 0; i < WIDTH; i++) {
        printf(" %c", i % 3 == 0 ? 'A' : (i % 3 == 1 ? 'B' : (i % 3 == 2 ? 'C' : ' ')));
        for (j = 0; j < HEIGHT; j++) {
            printf(" %c", game->board[i][j] == 'X' ? 'X' : 'O');
        }
        printf("\n");
    }
}

// Function to get a random position on the board
int get_random_position(game_t *game) {
    int i, j;
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    while (game->board[x][y] != ' ') {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    }
    return x * 3 + y;
}

// Function to make a move
void make_move(game_t *game, int x, int y) {
    if (game->board[x][y] == ' ') {
        game->board[x][y] = 'X';
        game->score++;
    }
}

// Function to check if the game is over
int check_game_over(game_t *game) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (game->board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    game_t game = {
        .board = {
            { ' ', ' ', ' ' },
            { ' ', ' ', ' ' },
            { ' ', ' ', ' ' }
        },
        .score = 0
    };

    while (1) {
        print_board(&game);
        int x = get_random_position(&game);
        make_move(&game, x / 3, x % 3);
        if (check_game_over(&game)) {
            break;
        }
    }

    printf("Game over! Final score: %d\n", game.score);
    return 0;
}