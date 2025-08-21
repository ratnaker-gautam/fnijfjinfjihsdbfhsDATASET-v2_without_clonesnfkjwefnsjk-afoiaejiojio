//Falcon-180B DATASET v1.0 Category: Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_MINES 10

char board[HEIGHT][WIDTH];
int num_mines = 0;
int num_revealed = 0;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = '.';
        }
    }
    for (int i = 0; i < NUM_MINES; i++) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (board[x][y] == '*');
        board[x][y] = '*';
        num_mines++;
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

int reveal_tile(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return -1;
    }
    if (board[x][y] == '*') {
        board[x][y] = 'X';
        num_revealed++;
        return 1;
    } else if (board[x][y] == '.') {
        board[x][y] = '.';
        return 0;
    }
    return -1;
}

int check_win() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == '.') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    init_board();
    print_board();
    int game_over = 0;
    while (!game_over) {
        int x, y;
        printf("Enter tile to reveal (x y): ");
        scanf("%d %d", &x, &y);
        int result = reveal_tile(x, y);
        if (result == 1) {
            printf("You hit a mine! Game over.\n");
            game_over = 1;
        } else if (result == 0) {
            if (check_win()) {
                printf("Congratulations! You won!\n");
                game_over = 1;
            }
        }
        print_board();
    }
    return 0;
}