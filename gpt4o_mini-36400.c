//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 3

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX[NUM_GHOSTS], ghostY[NUM_GHOSTS];
int score = 0, lives = 3;

void setup_game() {
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            grid[y][x] = (rand() % 5) == 0 ? '.' : ' '; // Dots randomly placed

    // Place Pac-Man
    pacmanX = WIDTH / 2;
    pacmanY = HEIGHT / 2;
    grid[pacmanY][pacmanX] = 'P';

    // Place ghosts randomly
    for (int i = 0; i < NUM_GHOSTS; i++) {
        do {
            ghostX[i] = rand() % WIDTH;
            ghostY[i] = rand() % HEIGHT;
        } while (grid[ghostY[i]][ghostX[i]] != ' ' || (ghostX[i] == pacmanX && ghostY[i] == pacmanY));
        grid[ghostY[i]][ghostX[i]] = 'G';
    }
}

void draw_grid() {
    system("clear");
    printf("Score: %d | Lives: %d\n", score, lives);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

void move_pacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        // Check if Pac-Man collects a dot
        if (grid[newY][newX] == '.') {
            score++;
        }
        // Update grid
        grid[pacmanY][pacmanX] = ' ';
        pacmanX = newX;
        pacmanY = newY;
        grid[pacmanY][pacmanX] = 'P';
    }
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        int direction = rand() % 4; // 0: up, 1: down, 2: left, 3: right
        int newX = ghostX[i], newY = ghostY[i];
        
        if (direction == 0) newY--; // up
        else if (direction == 1) newY++; // down
        else if (direction == 2) newX--; // left
        else if (direction == 3) newX++; // right

        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
            if (newX == pacmanX && newY == pacmanY) {
                lives--;
                if (lives <= 0) {
                    printf("Game Over!\n");
                    exit(0);
                }
                newX = ghostX[i]; // Reset ghost position if it catches Pac-Man
                newY = ghostY[i];
            }
            grid[ghostY[i]][ghostX[i]] = ' '; // Clear old ghost position
            ghostX[i] = newX;
            ghostY[i] = newY;
            grid[ghostY[i]][ghostX[i]] = 'G'; // Update ghost position
        }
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
    
    return (ch != EOF) ? ch : -1;
}

int main() {
    srand(time(0));
    setup_game();

    while (1) {
        draw_grid();
        move_ghosts();

        int ch = kbhit();
        if (ch != -1) {
            switch (ch) {
                case 'w': move_pacman(0, -1); break; // Up
                case 's': move_pacman(0, 1); break; // Down
                case 'a': move_pacman(-1, 0); break; // Left
                case 'd': move_pacman(1, 0); break; // Right
            }
        }

        usleep(200000); // Control game speed
    }

    return 0;
}