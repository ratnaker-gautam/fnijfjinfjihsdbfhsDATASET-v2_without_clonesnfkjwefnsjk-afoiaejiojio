//Falcon-180B DATASET v1.0 Category: Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define NUM_MINES 10

char board[HEIGHT][WIDTH];
int num_mines_left;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = '.';
        }
    }
}

void place_mines() {
    int count = 0;
    while (count < NUM_MINES) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (board[x][y] == '*');
        board[x][y] = '*';
        count++;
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

int check_win() {
    int count = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == '*') {
                count++;
            }
        }
    }
    return count == NUM_MINES;
}

void reveal_cell(int x, int y) {
    if (board[x][y] == '*') {
        printf("You hit a mine! Game over.\n");
        exit(1);
    } else if (board[x][y] == '.') {
        board[x][y] = '0' + num_mines_left;
        num_mines_left--;
    } else {
        printf("You already revealed this cell.\n");
    }
}

int main() {
    srand(time(NULL));
    init_board();
    place_mines();
    int player_x = 0, player_y = 0;
    while (!check_win()) {
        print_board();
        int choice;
        printf("Enter your move (row col): ");
        scanf("%d %d", &choice, &choice);
        player_x = (player_x + choice) % HEIGHT;
        player_y = (player_y + choice) % WIDTH;
        reveal_cell(player_x, player_y);
    }
    printf("Congratulations! You won!\n");
    return 0;
}