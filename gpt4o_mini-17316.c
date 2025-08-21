//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pacmanX = 1, pacmanY = 1;
int score = 0;

void initGame() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                grid[y][x] = '#'; // Wall
            } else if (x % 2 == 0 && y % 2 == 0) {
                grid[y][x] = '.'; // Food
            } else {
                grid[y][x] = ' ';
            }
        }
    }
    grid[pacmanY][pacmanX] = 'P'; // Pac-Man
}

void printGrid() {
    system("clear");
    printf("Score: %d\n", score);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

int kbhit(void) {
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
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void updatePacman(char direction) {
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
    
    if (grid[pacmanY][pacmanX] == '.') {
        score += 10; // Increase score
    }
    
    grid[pacmanY][pacmanX] = 'P'; // Set new position for Pac-Man
}

int main() {
    char command;

    initGame();
    while (1) {
        printGrid();
        usleep(100000); // 0.1 second delay

        if (kbhit()) {
            command = getchar();
            if (command == 'q') {
                printf("Game Over! Final Score: %d\n", score);
                break;
            }
            updatePacman(command);
        }
    }

    return 0;
}