//Falcon-180B DATASET v1.0 Category: Table Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define BOARD_SIZE (HEIGHT * WIDTH)
#define NUM_PIECES (BOARD_SIZE - 1)
#define EMPTY_PIECE -1
#define PIECE_VALUE_RANGE (NUM_PIECES - 1)

int board[HEIGHT][WIDTH];

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = EMPTY_PIECE;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int generate_random_piece_value() {
    return rand() % PIECE_VALUE_RANGE + 1;
}

int generate_random_piece_position() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    while (board[y][x]!= EMPTY_PIECE) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    }
    return y * WIDTH + x;
}

void place_piece(int value, int position) {
    board[position / WIDTH][position % WIDTH] = value;
}

int main() {
    srand(time(NULL));
    init_board();

    int num_pieces_placed = 0;
    while (num_pieces_placed < NUM_PIECES) {
        int value = generate_random_piece_value();
        int position = generate_random_piece_position();
        if (num_pieces_placed == 0) {
            place_piece(value, position);
            num_pieces_placed++;
        } else {
            int dx = abs(position % WIDTH - (position - HEIGHT * WIDTH) % WIDTH);
            int dy = abs((position - HEIGHT * WIDTH) / WIDTH - position / WIDTH);
            if (dx == 0 && dy == 0) {
                place_piece(value, position);
                num_pieces_placed++;
            }
        }
    }

    print_board();

    return 0;
}