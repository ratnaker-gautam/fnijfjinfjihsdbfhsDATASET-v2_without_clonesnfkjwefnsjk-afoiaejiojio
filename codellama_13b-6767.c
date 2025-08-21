//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_BINGO_TILES 25

typedef struct {
    int row;
    int col;
} bingo_tile_t;

bingo_tile_t bingo_tiles[NUM_BINGO_TILES];
int called_tiles[NUM_BINGO_TILES];
int game_board[NUM_ROWS][NUM_COLS];

void init_game_board(void) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            game_board[i][j] = 0;
        }
    }
}

void init_bingo_tiles(void) {
    int i;
    for (i = 0; i < NUM_BINGO_TILES; i++) {
        bingo_tiles[i].row = rand() % NUM_ROWS;
        bingo_tiles[i].col = rand() % NUM_COLS;
    }
}

void print_game_board(void) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%3d ", game_board[i][j]);
        }
        printf("\n");
    }
}

void print_bingo_tiles(void) {
    int i;
    for (i = 0; i < NUM_BINGO_TILES; i++) {
        printf("[%d,%d] ", bingo_tiles[i].row, bingo_tiles[i].col);
    }
    printf("\n");
}

void print_called_tiles(void) {
    int i;
    for (i = 0; i < NUM_BINGO_TILES; i++) {
        printf("%d ", called_tiles[i]);
    }
    printf("\n");
}

void mark_tiles(int num) {
    int i;
    for (i = 0; i < NUM_BINGO_TILES; i++) {
        if (bingo_tiles[i].row == num || bingo_tiles[i].col == num) {
            called_tiles[i] = 1;
        }
    }
}

int check_bingo(void) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (game_board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

void play_game(void) {
    int i, num;

    init_game_board();
    init_bingo_tiles();

    printf("Welcome to Bingo!\n");
    printf("Game board:\n");
    print_game_board();
    printf("Bingo tiles:\n");
    print_bingo_tiles();

    for (i = 0; i < 75; i++) {
        num = rand() % 75 + 1;
        printf("Calling number: %d\n", num);
        mark_tiles(num);
        print_called_tiles();
        if (check_bingo()) {
            printf("Bingo! You won!\n");
            break;
        }
    }
}

int main(void) {
    srand(time(NULL));
    play_game();
    return 0;
}