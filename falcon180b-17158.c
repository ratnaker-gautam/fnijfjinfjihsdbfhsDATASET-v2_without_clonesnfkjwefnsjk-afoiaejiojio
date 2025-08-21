//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define MINES 20

char board[ROWS][COLS];
int mines_left;
int player_x, player_y;

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
    mines_left = MINES;
    player_x = 0;
    player_y = 0;
}

void place_mines() {
    int i;
    for (i = 0; i < MINES; i++) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (board[x][y] == '*');
        board[x][y] = '*';
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;
    if (new_x >= 0 && new_x < ROWS && new_y >= 0 && new_y < COLS && board[new_x][new_y]!= '*') {
        player_x = new_x;
        player_y = new_y;
    }
}

int main() {
    srand(time(NULL));
    init_board();
    place_mines();
    print_board();
    int choice;
    while (mines_left > 0) {
        printf("Enter your move (w/a/s/d): ");
        scanf("%d", &choice);
        switch (choice) {
            case 0:
                move_player(-1, 0);
                break;
            case 1:
                move_player(1, 0);
                break;
            case 2:
                move_player(0, -1);
                break;
            case 3:
                move_player(0, 1);
                break;
            default:
                printf("Invalid move\n");
        }
        if (board[player_x][player_y] == '*') {
            printf("You stepped on a mine! Game over.\n");
            break;
        }
        print_board();
    }
    if (mines_left == 0) {
        printf("Congratulations! You won the game.\n");
    }
    return 0;
}