//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'
#define DOT '.'
#define GHOST 'G'

char grid[HEIGHT][WIDTH];
int player_x, player_y;
int ghost_x, ghost_y;
int score;

void init_game() {
    // Initializes the game grid and places the player and ghost.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                grid[y][x] = WALL;  // Create walls
            } else {
                grid[y][x] = (rand() % 5 == 0) ? DOT : EMPTY; // Randomly place dots
            }
        }
    }
    player_x = 1;
    player_y = 1;
    ghost_x = WIDTH - 2;
    ghost_y = HEIGHT - 2;
    grid[player_y][player_x] = PLAYER;
    grid[ghost_y][ghost_x] = GHOST;
    score = 0;
}

void display_grid() {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return (ch != EOF) ? ch : -1;
}

void move_ghost() {
    // Very simple AI: move towards the player
    if (ghost_x < player_x) ghost_x++;
    else if (ghost_x > player_x) ghost_x--;
    if (ghost_y < player_y) ghost_y++;
    else if (ghost_y > player_y) ghost_y--;

    if (grid[ghost_y][ghost_x] == PLAYER) {
        system("clear");
        printf("Game Over!\nYour score: %d\n", score);
        exit(0);
    }
}

void update_position(int new_x, int new_y) {
    if (grid[new_y][new_x] != WALL) {
        grid[player_y][player_x] = EMPTY; // Leave the current position
        player_x = new_x;
        player_y = new_y;
        grid[player_y][player_x] = PLAYER; // Move to new position

        if (grid[player_y][player_x] == DOT) {
            score++;
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    init_game();
    
    while (1) {
        display_grid();
        move_ghost();

        if (kbhit()) {
            int ch = getchar();

            switch (ch) {
                case 'w': update_position(player_x, player_y - 1); break; // Up
                case 's': update_position(player_x, player_y + 1); break; // Down
                case 'a': update_position(player_x - 1, player_y); break; // Left
                case 'd': update_position(player_x + 1, player_y); break; // Right
                case 'q': return 0; // Quit
            }
        }
        usleep(100000); // Small delay
    }

    return 0;
}