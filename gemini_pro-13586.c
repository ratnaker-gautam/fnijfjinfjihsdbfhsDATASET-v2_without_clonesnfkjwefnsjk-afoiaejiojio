//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUM_BALLS 75

typedef struct {
    int number;
    bool marked;
} Cell;

typedef struct {
    Cell grid[BOARD_SIZE][BOARD_SIZE];
} Board;

typedef struct {
    Board boards[100];
    int num_boards;
} Game;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->grid[i][j].number = 0;
            board->grid[i][j].marked = false;
        }
    }
}

void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->grid[i][j].number);
        }
        printf("\n");
    }
}

void init_game(Game *game) {
    game->num_boards = 0;
}

void add_board(Game *game, Board *board) {
    game->boards[game->num_boards] = *board;
    game->num_boards++;
}

void print_game(Game *game) {
    for (int i = 0; i < game->num_boards; i++) {
        print_board(&game->boards[i]);
        printf("\n");
    }
}

int generate_random_number() {
    srand(time(NULL));
    return rand() % NUM_BALLS + 1;
}

bool is_winning_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        int row_count = 0;
        int col_count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->grid[i][j].marked) {
                row_count++;
            }
            if (board->grid[j][i].marked) {
                col_count++;
            }
        }
        if (row_count == BOARD_SIZE || col_count == BOARD_SIZE) {
            return true;
        }
    }
    return false;
}

void mark_number(Game *game, int number) {
    for (int i = 0; i < game->num_boards; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int k = 0; k < BOARD_SIZE; k++) {
                if (game->boards[i].grid[j][k].number == number) {
                    game->boards[i].grid[j][k].marked = true;
                }
            }
        }
    }
}

int main() {
    Game game;
    init_game(&game);

    Board board;
    init_board(&board);

    add_board(&game, &board);

    print_game(&game);

    int number;
    while (!is_winning_board(&board)) {
        number = generate_random_number();
        printf("Number: %d\n", number);
        mark_number(&game, number);
        print_game(&game);
    }

    printf("Winning board:\n");
    print_board(&board);

    return 0;
}