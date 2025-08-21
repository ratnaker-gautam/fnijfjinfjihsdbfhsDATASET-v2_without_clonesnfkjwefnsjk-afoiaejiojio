//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define EMPTY ' '
#define DOT '.'

typedef struct {
    int x;
    int y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;
int dotsRemaining;

void setup() {
    // Initialize grid with walls, dots, and empty spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                grid[y][x] = '#'; // walls
            } else {
                grid[y][x] = DOT; // dots
            }
        }
    }
    pacman.x = 1; pacman.y = 1; // Starting position of Pac-Man
    grid[pacman.y][pacman.x] = PACMAN;
    
    ghost.x = WIDTH - 2; ghost.y = HEIGHT - 2; // Starting position of ghost
    grid[ghost.y][ghost.x] = GHOST;

    dotsRemaining = (HEIGHT - 2) * (WIDTH - 2) - 1; // Dots left to collect
}

void draw() {
    system("clear"); // Clear the terminal screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
    printf("Dots remaining: %d\n", dotsRemaining);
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

void movePacman(char direction) {
    grid[pacman.y][pacman.x] = EMPTY; // Clear Pac-Man's current position

    if (direction == 'w' && grid[pacman.y - 1][pacman.x] != '#') 
        pacman.y--;
    else if (direction == 's' && grid[pacman.y + 1][pacman.x] != '#') 
        pacman.y++;
    else if (direction == 'a' && grid[pacman.y][pacman.x - 1] != '#') 
        pacman.x--;
    else if (direction == 'd' && grid[pacman.y][pacman.x + 1] != '#') 
        pacman.x++;
    
    if (grid[pacman.y][pacman.x] == DOT) 
        dotsRemaining--;

    grid[pacman.y][pacman.x] = PACMAN; // Place Pac-Man in the new position
}

void moveGhost() {
    int direction = rand() % 4; // Random movement for ghost
    int oldX = ghost.x, oldY = ghost.y;

    if (direction == 0 && grid[ghost.y - 1][ghost.x] != '#') // Move up
        ghost.y--;
    else if (direction == 1 && grid[ghost.y + 1][ghost.x] != '#') // Move down
        ghost.y++;
    else if (direction == 2 && grid[ghost.y][ghost.x - 1] != '#') // Move left
        ghost.x--;
    else if (direction == 3 && grid[ghost.y][ghost.x + 1] != '#') // Move right
        ghost.x++;

    // Check for collision with Pac-Man
    if (ghost.x == pacman.x && ghost.y == pacman.y) {
        printf("Game Over! The ghost caught you!\n");
        exit(0);
    }

    grid[oldY][oldX] = EMPTY; // Clear ghost's old position
    grid[ghost.y][ghost.x] = GHOST; // Place ghost in the new position
}

int main() {
    setup();
    while (dotsRemaining > 0) {
        draw();
        if (kbhit()) {
            char input = getchar(); // Get user input
            movePacman(input);
        }
        moveGhost();
        usleep(200000); // Speed of the game loop
    }
    printf("Congratulations! You have collected all the dots!\n");
    return 0;
}