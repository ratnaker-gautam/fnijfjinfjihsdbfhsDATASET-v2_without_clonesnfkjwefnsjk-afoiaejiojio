//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int board[HEIGHT][WIDTH];
int next_board[HEIGHT][WIDTH];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

void update() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = 0;
            if (i > 0 && board[i-1][j] == 1) count++;
            if (i < HEIGHT-1 && board[i+1][j] == 1) count++;
            if (j > 0 && board[i][j-1] == 1) count++;
            if (j < WIDTH-1 && board[i][j+1] == 1) count++;

            if (board[i][j] == 1 && count < 2) {
                next_board[i][j] = 0;
            }
            else if (board[i][j] == 0 && count == 3) {
                next_board[i][j] = 1;
            }
            else {
                next_board[i][j] = board[i][j];
            }
        }
    }
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    initialize();

    while (1) {
        printf("Current state:\n");
        print_board(board);
        update();
        draw();
        printf("Next state:\n");
        print_board(next_board);
        printf("\nPress any key to continue...");
        getchar();
    }

    return 0;
}