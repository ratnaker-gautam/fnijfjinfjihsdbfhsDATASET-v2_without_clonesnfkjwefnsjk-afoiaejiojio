//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define CELL_SIZE 10

typedef struct {
    int x, y;
} Coord;

typedef struct {
    int alive;
    Coord pos;
} Cell;

void init_board(Cell *board, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        board[i].alive = 0;
    }
}

void draw_cell(Cell cell) {
    printf("%c", cell.alive ? 'X' : ' ');
}

void draw_board(Cell *board, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            draw_cell(board[y * width + x]);
        }
        printf("\n");
    }
}

int count_neighbors(Cell *board, int width, int height, Coord coord) {
    int count = 0;
    for (int y = coord.y - 1; y <= coord.y + 1; y++) {
        for (int x = coord.x - 1; x <= coord.x + 1; x++) {
            if (x >= 0 && x < width && y >= 0 && y < height) {
                if (board[y * width + x].alive) {
                    count++;
                }
            }
        }
    }
    return count;
}

void update_cell(Cell *board, int width, int height, Coord coord) {
    int count = count_neighbors(board, width, height, coord);
    if (count == 3) {
        board[coord.y * width + coord.x].alive = 1;
    } else if (count == 2) {
        board[coord.y * width + coord.x].alive = board[coord.y * width + coord.x].alive;
    } else {
        board[coord.y * width + coord.x].alive = 0;
    }
}

void update_board(Cell *board, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            update_cell(board, width, height, (Coord){x, y});
        }
    }
}

int main() {
    Cell board[WIDTH * HEIGHT];
    init_board(board, WIDTH, HEIGHT);

    int generation = 0;
    while (1) {
        draw_board(board, WIDTH, HEIGHT);
        update_board(board, WIDTH, HEIGHT);
        generation++;
        printf("Generation: %d\n", generation);
        sleep(1);
    }

    return 0;
}