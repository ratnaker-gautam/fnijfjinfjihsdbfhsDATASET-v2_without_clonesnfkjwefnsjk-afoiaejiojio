//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

// Function to initialize the game board
void initialize_game_board(int board[][10], int board_size) {
    srand(time(NULL));
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            int random_number = (rand() % 10) + 1;
            board[i][j] = random_number;
        }
    }
}

// Function to print the game board
void print_game_board(int board[][10], int board_size) {
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if there are any enemies left on the board
int is_game_over(int board[][10], int board_size) {
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            if (board[i][j] > 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to move the player left
void move_left(int player_x, int player_y, int board[][10], int board_size) {
    if (player_x > 0) {
        player_x--;
    }
}

// Function to move the player right
void move_right(int player_x, int player_y, int board[][10], int board_size) {
    if (player_x < 9) {
        player_x++;
    }
}

// Function to move the player up
void move_up(int player_x, int player_y, int board[][10], int board_size) {
    if (player_y > 0) {
        player_y--;
    }
}

// Function to move the player down
void move_down(int player_x, int player_y, int board[][10], int board_size) {
    if (player_y < 9) {
        player_y++;
    }
}

// Function to shoot a bullet
void shoot_bullet(int player_x, int player_y, int board[][10], int board_size) {
    if (board[player_x][player_y] == 0) {
        board[player_x][player_y] = 1;
    }
}

// Function to handle player input
void handle_input(int player_x, int player_y, int board[][10], int board_size) {
    char input;
    printf("Enter direction: ");
    scanf(" %c", &input);

    if (input == 'a') {
        move_left(player_x, player_y, board, board_size);
    } else if (input == 'd') {
        move_right(player_x, player_y, board, board_size);
    } else if (input == 'w') {
        move_up(player_x, player_y, board, board_size);
    } else if (input =='s') {
        move_down(player_x, player_y, board, board_size);
    } else if (input == 'z') {
        shoot_bullet(player_x, player_y, board, board_size);
    } else {
        printf("Invalid input!\n");
    }
}

// Function to check for collision between bullet and enemy
int check_collision(int player_x, int player_y, int board[][10], int board_size) {
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            if (board[i][j] > 0 && abs(player_x - i) <= 1 && abs(player_y - j) <= 1) {
                return 1;
            }
        }
    }
    return 0;
}

// Main game loop
int main() {
    int board[10][10] = {0};
    initialize_game_board(board, 10);

    int player_x = 5;
    int player_y = 5;

    while (is_game_over(board, 10) == 0) {
        print_game_board(board, 10);
        handle_input(player_x, player_y, board, 10);

        if (check_collision(player_x, player_y, board, 10) == 1) {
            break;
        }

        if (board[player_x][player_y] == 0) {
            board[player_x][player_y] = 2;
        }
    }

    printf("Game Over!\n");
    return 0;
}