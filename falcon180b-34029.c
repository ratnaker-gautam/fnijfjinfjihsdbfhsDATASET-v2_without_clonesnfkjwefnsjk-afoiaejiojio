//Falcon-180B DATASET v1.0 Category: Pac-Man Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_WIDTH 21
#define BOARD_HEIGHT 11

void draw_board(char board[BOARD_HEIGHT][BOARD_WIDTH]) {
    int i, j;
    for(i = 0; i < BOARD_HEIGHT; i++) {
        for(j = 0; j < BOARD_WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void initialize_board(char board[BOARD_HEIGHT][BOARD_WIDTH]) {
    int i, j;
    for(i = 0; i < BOARD_HEIGHT; i++) {
        for(j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = '#';
        }
    }
}

void place_dot(char board[BOARD_HEIGHT][BOARD_WIDTH], int x, int y) {
    board[y][x] = '.';
}

void place_pacman(char board[BOARD_HEIGHT][BOARD_WIDTH], int x, int y) {
    board[y][x] = 'P';
}

void move_up(char board[BOARD_HEIGHT][BOARD_WIDTH], int *x, int *y) {
    (*y)--;
    if(*y < 0) {
        (*y) = BOARD_HEIGHT - 1;
    }
}

void move_down(char board[BOARD_HEIGHT][BOARD_WIDTH], int *x, int *y) {
    (*y)++;
    if(*y >= BOARD_HEIGHT) {
        (*y) = 0;
    }
}

void move_left(char board[BOARD_HEIGHT][BOARD_WIDTH], int *x, int *y) {
    (*x)--;
    if(*x < 0) {
        (*x) = BOARD_WIDTH - 1;
    }
}

void move_right(char board[BOARD_HEIGHT][BOARD_WIDTH], int *x, int *y) {
    (*x)++;
    if(*x >= BOARD_WIDTH) {
        (*x) = 0;
    }
}

int main() {
    srand(time(NULL));

    char board[BOARD_HEIGHT][BOARD_WIDTH];
    initialize_board(board);

    int pacman_x = 0;
    int pacman_y = 0;

    while(1) {
        system("clear");
        draw_board(board);

        if(pacman_x == 0 && pacman_y == 0) {
            place_pacman(board, pacman_x, pacman_y);
        }

        int choice = rand() % 4;
        switch(choice) {
            case 0:
                move_up(board, &pacman_x, &pacman_y);
                break;
            case 1:
                move_down(board, &pacman_x, &pacman_y);
                break;
            case 2:
                move_left(board, &pacman_x, &pacman_y);
                break;
            case 3:
                move_right(board, &pacman_x, &pacman_y);
                break;
        }

        usleep(100000);
    }

    return 0;
}