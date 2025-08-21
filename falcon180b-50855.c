//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: authentic
#include <stdio.h>

#define BOARD_SIZE 10
#define NUM_MINES 10

char board[BOARD_SIZE][BOARD_SIZE];
int num_mines = 0;
int flag_count = 0;
int x, y;

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '0';
        }
    }
}

void place_mines() {
    for (int i = 0; i < NUM_MINES; i++) {
        do {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_SIZE;
        } while (board[x][y] == '*');
        board[x][y] = '*';
        num_mines++;
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == '*') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    init_board();
    place_mines();
    int game_over = 0;
    while (!game_over) {
        print_board();
        int x, y;
        printf("Enter coordinates: ");
        scanf("%d %d", &x, &y);
        if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
            printf("Invalid coordinates.\n");
        } else if (board[x][y] == '*') {
            printf("Game over! You hit a mine.\n");
            game_over = 1;
        } else if (board[x][y] == '0') {
            int count = 0;
            if (x > 0 && board[x-1][y] == '*') count++;
            if (x < BOARD_SIZE-1 && board[x+1][y] == '*') count++;
            if (y > 0 && board[x][y-1] == '*') count++;
            if (y < BOARD_SIZE-1 && board[x][y+1] == '*') count++;
            if (count == 0) {
                board[x][y] = '0';
            } else {
                board[x][y] = (char) (count + '0');
            }
        } else {
            printf("You already revealed this tile.\n");
        }
        if (check_win()) {
            printf("Congratulations! You won!\n");
            game_over = 1;
        }
    }
    return 0;
}