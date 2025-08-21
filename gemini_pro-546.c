//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the game board
#define WIDTH 10
#define HEIGHT 10
char board[HEIGHT][WIDTH];

// define the player's position
int player_x = 0;
int player_y = 0;

// define the goal's position
int goal_x = 9;
int goal_y = 9;

// define the obstacles' positions
int obstacles[10][2] = {
    {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6},
    {7, 7}, {8, 8}, {1, 1}, {1, 5}, {5, 1}
};

// initialize the game board
void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // place the player on the board
    board[player_x][player_y] = 'P';

    // place the goal on the board
    board[goal_x][goal_y] = 'G';

    // place the obstacles on the board
    for (int i = 0; i < 10; i++) {
        board[obstacles[i][0]][obstacles[i][1]] = 'O';
    }
}

// print the game board
void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// move the player
void move_player(int dx, int dy) {
    // check if the player is trying to move off the board
    if (player_x + dx < 0 || player_x + dx >= WIDTH || player_y + dy < 0 || player_y + dy >= HEIGHT) {
        return;
    }

    // check if the player is trying to move into an obstacle
    for (int i = 0; i < 10; i++) {
        if (player_x + dx == obstacles[i][0] && player_y + dy == obstacles[i][1]) {
            return;
        }
    }

    // move the player
    board[player_x][player_y] = ' ';
    player_x += dx;
    player_y += dy;
    board[player_x][player_y] = 'P';
}

// check if the player has reached the goal
int check_win() {
    return player_x == goal_x && player_y == goal_y;
}

// main game loop
int main() {
    // initialize the game board
    init_board();

    // print the game board
    print_board();

    // get the player's input
    while (!check_win()) {
        char input = getchar();

        // move the player based on the input
        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
        }

        // print the game board
        print_board();
    }

    // the player has reached the goal
    printf("You win!\n");

    return 0;
}