//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2

char grid[HEIGHT][WIDTH + 1];
int playerX, playerY;
int score = 0;

struct Ghost {
    int x, y;
};

struct Ghost ghosts[GHOST_COUNT];

void initGame() {
    playerX = WIDTH / 2;
    playerY = HEIGHT / 2;
    grid[playerY][playerX] = 'P'; // Player representation

    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i].x = rand() % WIDTH;
        ghosts[i].y = rand() % HEIGHT;
        grid[ghosts[i].y][ghosts[i].x] = 'G'; // Ghost representation
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] != 'P' && grid[y][x] != 'G') {
                grid[y][x] = '.'; // Empty path
            }
        }
        grid[y][WIDTH] = '\0'; // Null-terminate the strings
    }
}

void drawGrid() {
    system("clear");
    printf("Score: %d\n", score);
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", grid[y]);
    }
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void updateGhosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        grid[ghosts[i].y][ghosts[i].x] = '.'; // Clear old ghost position
        if (rand() % 2) {
            ghosts[i].x += (rand() % 3) - 1; // Move ghost randomly
            ghosts[i].y += (rand() % 3) - 1;
        }
        // Keep ghosts within bounds
        if (ghosts[i].x < 0) ghosts[i].x = 0;
        if (ghosts[i].x >= WIDTH) ghosts[i].x = WIDTH - 1;
        if (ghosts[i].y < 0) ghosts[i].y = 0;
        if (ghosts[i].y >= HEIGHT) ghosts[i].y = HEIGHT - 1;
        grid[ghosts[i].y][ghosts[i].x] = 'G'; // New ghost position
    }
}

void movePlayer(int dx, int dy) {
    int newX = playerX + dx;
    int newY = playerY + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (grid[newY][newX] == '.') {
            score++;
        }
        grid[playerY][playerX] = '.'; // Clear old player position
        playerX = newX;
        playerY = newY;
        grid[playerY][playerX] = 'P'; // New player position
    }
}

int main() {
    srand(time(NULL));
    initGame();

    while (1) {
        drawGrid();
        updateGhosts();

        if (kbhit()) {
            char ch = getchar();
            switch (ch) {
                case 'w': movePlayer(0, -1); break; // Up
                case 's': movePlayer(0, 1); break;  // Down
                case 'a': movePlayer(-1, 0); break; // Left
                case 'd': movePlayer(1, 0); break;  // Right
                case 'q': exit(0); // Quit
            }
        }
        usleep(200000); // Delay for smooth gameplay
    }

    return 0;
}