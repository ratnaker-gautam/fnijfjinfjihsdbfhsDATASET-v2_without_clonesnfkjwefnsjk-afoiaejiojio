//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int score = 0;

void initializeGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT-1 || j == 0 || j == WIDTH-1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = '.'; // Food
            }
        }
    }
    // Place Pac-Man
    pacmanX = 1;
    pacmanY = 1;
    grid[pacmanY][pacmanX] = 'P';
}

void printGrid() {
    system("clear"); // Clear the console for Linux
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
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

void movePacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;
    if (grid[newY][newX] != '#') {
        if (grid[newY][newX] == '.') {
            score++;
        }
        grid[pacmanY][pacmanX] = '.'; // Clear old position
        pacmanX = newX;
        pacmanY = newY;
        grid[pacmanY][pacmanX] = 'P'; // Update new position
    }
}

int main() {
    initializeGrid();
    while (1) {
        printGrid();
        if (kbhit()) {
            char c = getchar();
            switch (c) {
                case 'w': movePacman(0, -1); break; // Up
                case 's': movePacman(0, 1); break;  // Down
                case 'a': movePacman(-1, 0); break; // Left
                case 'd': movePacman(1, 0); break;  // Right
                case 'q': exit(0);                   // Quit
            }
        }
        usleep(100000); // Delay for smoother movement
    }
    return 0;
}