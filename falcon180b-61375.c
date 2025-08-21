//Falcon-180B DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_ATTEMPTS 10
#define MINE_COUNT 10

char board[HEIGHT][WIDTH];
int attempts;
int mines_left;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = '.';
        }
    }
    mines_left = MINE_COUNT;
}

void place_mines() {
    srand(time(NULL));
    for (int i = 0; i < MINE_COUNT; i++) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (board[x][y] == '*');
        board[x][y] = '*';
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void reveal_tile(int x, int y) {
    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
        if (board[x][y] == '*') {
            printf("You hit a mine! Game over.\n");
            exit(1);
        } else if (board[x][y] == '.') {
            printf("You revealed an empty tile.\n");
        } else {
            printf("You revealed a tile with the number %d.\n", board[x][y] - '0');
        }
        attempts++;
        if (attempts == MAX_ATTEMPTS) {
            printf("You won the game!\n");
            exit(0);
        }
    } else {
        printf("Invalid coordinates.\n");
    }
}

void play_game() {
    init_board();
    place_mines();
    print_board();
    int player_x, player_y;
    while (1) {
        printf("Enter your coordinates (x y): ");
        scanf("%d %d", &player_x, &player_y);
        reveal_tile(player_x, player_y);
        if (mines_left == 0 || attempts == MAX_ATTEMPTS) break;
    }
}

int main() {
    play_game();
    return 0;
}