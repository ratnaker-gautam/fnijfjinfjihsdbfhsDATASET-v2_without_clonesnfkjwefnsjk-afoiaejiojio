//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SQUARES 9
#define X_PLAYER 1
#define O_PLAYER 2

int squares[NUM_SQUARES];

void print_squares() {
    int i;
    printf("  1 | 2 | 3\n");
    printf("  ---------\n");
    printf("  4 | 5 | 6\n");
    printf("  ---------\n");
    printf("  7 | 8 | 9\n");
    for (i = 0; i < NUM_SQUARES; i++) {
        if (squares[i] == X_PLAYER) {
            printf("  X ");
        } else if (squares[i] == O_PLAYER) {
            printf("  O ");
        } else {
            printf("   ");
        }
        if (i == 2 || i == 5 || i == 8) {
            printf("|\n");
        }
    }
    printf("\n");
}

void clear_squares() {
    int i;
    for (i = 0; i < NUM_SQUARES; i++) {
        squares[i] = 0;
    }
}

int get_human_move() {
    int move;
    printf("Enter a number between 1 and 9: ");
    scanf("%d", &move);
    while (move < 1 || move > 9) {
        printf("Invalid move. Enter a number between 1 and 9: ");
        scanf("%d", &move);
    }
    return move;
}

int get_computer_move() {
    int move = rand() % NUM_SQUARES + 1;
    while (squares[move] != 0) {
        move = rand() % NUM_SQUARES + 1;
    }
    return move;
}

void play_game() {
    int human_move, computer_move;
    int game_over = 0;
    clear_squares();
    while (!game_over) {
        print_squares();
        human_move = get_human_move();
        squares[human_move] = X_PLAYER;
        computer_move = get_computer_move();
        squares[computer_move] = O_PLAYER;
        if (check_win()) {
            print_squares();
            printf("You win!\n");
            game_over = 1;
        } else if (check_draw()) {
            print_squares();
            printf("It's a draw!\n");
            game_over = 1;
        }
    }
}

int check_win() {
    int i, j, k;
    for (i = 0; i < NUM_SQUARES; i++) {
        if (squares[i] == X_PLAYER) {
            for (j = 0; j < NUM_SQUARES; j++) {
                if (squares[j] == O_PLAYER) {
                    for (k = 0; k < NUM_SQUARES; k++) {
                        if (squares[k] == X_PLAYER) {
                            if (i == j && j == k) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

int check_draw() {
    int i;
    for (i = 0; i < NUM_SQUARES; i++) {
        if (squares[i] == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    play_game();
    return 0;
}