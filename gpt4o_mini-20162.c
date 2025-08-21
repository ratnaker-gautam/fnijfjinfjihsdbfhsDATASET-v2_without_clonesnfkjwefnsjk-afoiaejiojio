//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX[2], ghostY[2];
int score = 0;

void initGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = ' '; // Free space
            }
        }
    }

    pacmanX = 1;
    pacmanY = 1;
    grid[pacmanY][pacmanX] = 'P'; // Pac-Man

    // Initialize ghosts' positions
    ghostX[0] = 4; ghostY[0] = 2;
    ghostX[1] = 5; ghostY[1] = 5;
    grid[ghostY[0]][ghostX[0]] = 'G'; // Ghost
    grid[ghostY[1]][ghostX[1]] = 'G'; // Ghost
}

void drawGrid() {
    system("clear");
    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void moveGhosts() {
    for (int i = 0; i < 2; i++) {
        int direction = rand() % 4; // Up, Down, Left, Right
        int newX = ghostX[i];
        int newY = ghostY[i];

        if (direction == 0 && grid[newY - 1][newX] != '#') { // Move up
            newY--;
        } else if (direction == 1 && grid[newY + 1][newX] != '#') { // Move down
            newY++;
        } else if (direction == 2 && grid[newY][newX - 1] != '#') { // Move left
            newX--;
        } else if (direction == 3 && grid[newY][newX + 1] != '#') { // Move right
            newX++;
        }

        // Update ghost's position in grid
        grid[ghostY[i]][ghostX[i]] = ' ';
        ghostX[i] = newX;
        ghostY[i] = newY;
        grid[ghostY[i]][ghostX[i]] = 'G'; // Draw ghost in new position
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void movePacman(char direction) {
    grid[pacmanY][pacmanX] = ' '; // Clear old position

    if (direction == 'w' && grid[pacmanY - 1][pacmanX] != '#') {
        pacmanY--;
    } else if (direction == 's' && grid[pacmanY + 1][pacmanX] != '#') {
        pacmanY++;
    } else if (direction == 'a' && grid[pacmanY][pacmanX - 1] != '#') {
        pacmanX--;
    } else if (direction == 'd' && grid[pacmanY][pacmanX + 1] != '#') {
        pacmanX++;
    }
    
    // Check for collision with ghosts
    for (int i = 0; i < 2; i++) {
        if (pacmanX == ghostX[i] && pacmanY == ghostY[i]) {
            printf("Game Over! Final Score: %d\n", score);
            exit(0);
        }
    }

    grid[pacmanY][pacmanX] = 'P'; // Move Pac-Man to new position
}

int main() {
    initGame();
    while (1) {
        drawGrid();
        moveGhosts();
        usleep(200000); // Sleep for a short duration

        // Check for keyboard input
        if (kbhit()) {
            char input = kbhit();
            movePacman(input);
        }
    }
    return 0;
}