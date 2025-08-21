//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'C'
#define GHOST 'G'
#define FOOD '.'
#define EMPTY ' '

char board[HEIGHT][WIDTH];
int pacman_x = 1, pacman_y = 1; 
int ghost_x = WIDTH - 2, ghost_y = HEIGHT - 2;
int food_count = 0;

void initialize_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = '#'; // walls around the game area
            } else {
                board[i][j] = EMPTY; // empty space
            }
        }
    }
    board[pacman_y][pacman_x] = PACMAN; // place Pac-Man on the board
    board[ghost_y][ghost_x] = GHOST; // place Ghost on the board
}

void place_food() {
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = FOOD;
                food_count++;
            }
        }
    }
}

void draw_board() {
    printf("\033[H\033[J"); // clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
    printf("Food remaining: %d\n", food_count);
}

char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_pacman(char direction) {
    board[pacman_y][pacman_x] = EMPTY; // clear current position

    switch (direction) {
        case 'w':
            if (board[pacman_y - 1][pacman_x] != '#' && pacman_y > 1) pacman_y--;
            break;
        case 's':
            if (board[pacman_y + 1][pacman_x] != '#' && pacman_y < HEIGHT - 2) pacman_y++;
            break;
        case 'a':
            if (board[pacman_y][pacman_x - 1] != '#' && pacman_x > 1) pacman_x--;
            break;
        case 'd':
            if (board[pacman_y][pacman_x + 1] != '#' && pacman_x < WIDTH - 2) pacman_x++;
            break;
    }

    if (board[pacman_y][pacman_x] == FOOD) {
        food_count--;
    }
    board[pacman_y][pacman_x] = PACMAN; // update position
}

void move_ghost() {
    board[ghost_y][ghost_x] = EMPTY; // clear ghost's current position

    if (pacman_x < ghost_x && board[ghost_y][ghost_x - 1] != '#') 
        ghost_x--; // move left

    else if (pacman_x > ghost_x && board[ghost_y][ghost_x + 1] != '#') 
        ghost_x++; // move right

    if (pacman_y < ghost_y && board[ghost_y - 1][ghost_x] != '#') 
        ghost_y--; // move up

    else if (pacman_y > ghost_y && board[ghost_y + 1][ghost_x] != '#') 
        ghost_y++; // move down

    board[ghost_y][ghost_x] = GHOST; // update position
}

int main() {
    initialize_board();
    place_food();
    
    while (food_count > 0) {
        draw_board();
        char direction = getch(); // get input
        move_pacman(direction);
        move_ghost();
    }
    
    printf("You collected all the food! Game Over!\n");
    return 0;
}