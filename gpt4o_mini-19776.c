//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2

char map[HEIGHT][WIDTH + 1];
int pacman_x, pacman_y;
int score = 0;

struct Ghost {
    int x, y;
} ghosts[GHOST_COUNT];

void initialize_game() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = '#'; // Wall
            } else {
                map[i][j] = ' '; // Empty space
            }
        }
    }
    map[1][1] = '.'; // Food
    map[3][3] = '.'; // Food
    pacman_x = 1; pacman_y = 1; // Initial Pacman position

    // Initialize ghosts
    ghosts[0] = (struct Ghost){3, 5};
    ghosts[1] = (struct Ghost){8, 8};
}

void print_map() {
    system("clear");
    for (int i = 0; i < HEIGHT; ++i) {
        printf("%s\n", map[i]);
    }
    printf("Score: %d\n", score);
}

void handle_input(char input) {
    int new_x = pacman_x;
    int new_y = pacman_y;

    if (input == 'w') new_y--;
    else if (input == 's') new_y++;
    else if (input == 'a') new_x--;
    else if (input == 'd') new_x++;

    if (map[new_y][new_x] != '#') {
        pacman_x = new_x;
        pacman_y = new_y;

        if (map[new_y][new_x] == '.') {
            score += 10; // Increase score
            map[new_y][new_x] = ' '; // Remove the food
        }
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; ++i) {
        int ghost_x = ghosts[i].x;
        int ghost_y = ghosts[i].y;

        if (rand() % 2 == 0) ghost_x++; // Move right
        else ghost_x--; // Move left

        if (ghost_x <= 0 || ghost_x >= WIDTH - 1) ghost_x = ghosts[i].x; // Stay within bounds

        if (rand() % 2 == 0) ghost_y++; // Move down
        else ghost_y--; // Move up

        if (ghost_y <= 0 || ghost_y >= HEIGHT - 1) ghost_y = ghosts[i].y; // Stay within bounds

        ghosts[i].x = ghost_x;
        ghosts[i].y = ghost_y;

        // Check if ghost caught Pac-Man
        if (ghost_x == pacman_x && ghost_y == pacman_y) {
            printf("Game Over! Final Score: %d\n", score);
            exit(0);
        }
    }
}

int main() {
    initialize_game();
    
    while (1) {
        print_map();
        move_ghosts();
        if (kbhit()) {
            char input = getchar();
            handle_input(input);
        }
        usleep(200000); // Sleep for 200 ms to control game speed
    }
    
    return 0;
}