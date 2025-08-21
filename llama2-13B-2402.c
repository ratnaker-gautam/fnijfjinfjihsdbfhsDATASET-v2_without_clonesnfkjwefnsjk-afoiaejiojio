//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10
#define PIECE_SIZE 3

typedef struct {
    int row;
    int col;
} piece_t;

piece_t pieces[100];
int piece_count = 0;

void init_game() {
    int i;
    for (i = 0; i < 100; i++) {
        pieces[i].row = i / 10;
        pieces[i].col = i % 10;
    }
    srand(time(NULL));
    shuffle_pieces();
}

void shuffle_pieces() {
    int i, j;
    piece_t temp;
    for (i = 0; i < 100; i++) {
        for (j = i + 1; j < 100; j++) {
            temp = pieces[i];
            pieces[i] = pieces[j];
            pieces[j] = temp;
        }
    }
}

void print_game_board() {
    int i, j;
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            if (i * TABLE_COLS + j == piece_count) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void make_move(int row, int col) {
    int i, j;
    for (i = 0; i < 100; i++) {
        if (pieces[i].row == row && pieces[i].col == col) {
            pieces[i].row = -1;
            pieces[i].col = -1;
            piece_count--;
            break;
        }
    }
    shuffle_pieces();
    print_game_board();
}

int main() {
    init_game();
    print_game_board();
    while (piece_count > 0) {
        int user_input;
        printf("Enter row and col (0-9): ");
        scanf("%d%d", &user_input, &user_input);
        make_move(user_input / 10, user_input % 10);
    }
    printf("Game Over! You won!\n");
    return 0;
}