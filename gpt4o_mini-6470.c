//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 10
#define HEIGHT 10

char grid[HEIGHT][WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', 'G', '#', '#', '#', '#', '#', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

int player_x = 1, player_y = 1;
int score = 0;

struct termios oldt, newt;

void init_terminal() {
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

void print_grid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player_y && j == player_x)
                printf("P ");
            else
                printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int check_collision(int new_x, int new_y) {
    return (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT || grid[new_y][new_x] == '#');
}

void move_player(char direction) {
    int new_x = player_x;
    int new_y = player_y;

    if (direction == 'w') new_y--;
    else if (direction == 's') new_y++;
    else if (direction == 'a') new_x--;
    else if (direction == 'd') new_x++;

    if (!check_collision(new_x, new_y)) {
        if (grid[new_y][new_x] == ' ') {
            grid[new_y][new_x] = ' ';
            score++;
        }
        player_x = new_x;
        player_y = new_y;
    }
}

void move_ghost() {
    int ghost_x = 3, ghost_y = 8; // The ghost starting position
    int new_ghost_x = ghost_x + (rand() % 3 - 1); // Random horizontal movement
    int new_ghost_y = ghost_y + (rand() % 3 - 1); // Random vertical movement

    if (!check_collision(new_ghost_x, new_ghost_y)) {
        ghost_x = new_ghost_x;
        ghost_y = new_ghost_y;
    }
    if (ghost_x == player_x && ghost_y == player_y) {
        printf("Game Over! Final Score: %d\n", score);
        reset_terminal();
        exit(0);
    }
}

void game_loop() {
    char direction;
    while (1) {
        print_grid();
        move_ghost();
        if (read(STDIN_FILENO, &direction, 1) < 0) break; // read input
        move_player(direction);
    }
}

int main() {
    init_terminal();
    game_loop();
    reset_terminal();
    return 0;
}