//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 15

typedef struct {
    int x, y;
} Pacman;

typedef struct {
    int x, y;
} Ghost;

char grid[HEIGHT][WIDTH];
Pacman pacman;
Ghost ghost;

void initialize() {
    // Initialize grid with walls and dots
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = '.'; // Dot
            }
        }
    }
    // Set initial positions
    pacman.x = 1; pacman.y = 1;
    ghost.x = WIDTH - 2; ghost.y = HEIGHT - 2;
}

void draw() {
    system("clear"); // Clear console
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == pacman.y && j == pacman.x) {
                printf("P");
            } else if (i == ghost.y && j == ghost.x) {
                printf("G");
            } else {
                printf("%c", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int kbhit() { // Check for key press without blocking
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_pacman(char direction) {
    int new_x = pacman.x, new_y = pacman.y;
    switch (direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
    }
    
    // Check for wall collision
    if (grid[new_y][new_x] != '#') {
        pacman.x = new_x;
        pacman.y = new_y;
    }
}

void move_ghost() {
    if (pacman.x < ghost.x) ghost.x--;
    if (pacman.x > ghost.x) ghost.x++;
    if (pacman.y < ghost.y) ghost.y--;
    if (pacman.y > ghost.y) ghost.y++;
}

int main() {
    char input;
    initialize();
    while (1) {
        draw();
        if (kbhit()) {
            input = getchar();
            if (input == 'q') { // Quit the game
                break;
            }
            move_pacman(input);
        }
        move_ghost();
        usleep(150000); // Delay for smoother movement
    }
    return 0;
}