//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 15
#define HEIGHT 10
#define NUM_GHOSTS 3
#define DOTS 5

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH + 1] = {
    "###############",
    "#.....#.......#",
    "#.###.#.#####.#",
    "#...#.#.......#",
    "###.#.#########",
    "#.............#",
    "###############",
};

Position pacman;
Position ghosts[NUM_GHOSTS];
int score = 0;
int gameOver = 0;

void drawMaze() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.y && j == pacman.x)
                printf("P");
            else {
                int ghostFound = 0;
                for (int g = 0; g < NUM_GHOSTS; g++) {
                    if (ghosts[g].x == j && ghosts[g].y == i) {
                        printf("G");
                        ghostFound = 1;
                        break;
                    }
                }
                if (!ghostFound) {
                    printf("%c", maze[i][j]);
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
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

void moveGhosts() {
    for (int g = 0; g < NUM_GHOSTS; g++) {
        int direction = rand() % 4;
        int newX = ghosts[g].x;
        int newY = ghosts[g].y;

        switch (direction) {
            case 0: newY--; break; // Up
            case 1: newX++; break; // Right
            case 2: newY++; break; // Down
            case 3: newX--; break; // Left
        }

        if (maze[newY][newX] != '#' && newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
            ghosts[g].x = newX;
            ghosts[g].y = newY;
        }
    }
}

void updateGame() {
    for (int g = 0; g < NUM_GHOSTS; g++) {
        if (pacman.x == ghosts[g].x && pacman.y == ghosts[g].y) {
            gameOver = 1;
            return;
        }
    }

    if (maze[pacman.y][pacman.x] == '.') {
        score++;
        maze[pacman.y][pacman.x] = ' ';
    }
}

void initializeGame() {
    pacman.x = 1;
    pacman.y = 1;
    for (int g = 0; g < NUM_GHOSTS; g++) {
        while (1) {
            ghosts[g].x = rand() % (WIDTH - 2) + 1;
            ghosts[g].y = rand() % (HEIGHT - 2) + 1;
            if (maze[ghosts[g].y][ghosts[g].x] != '#' && 
                !(ghosts[g].x == pacman.x && ghosts[g].y == pacman.y)) {
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initializeGame();

    while (!gameOver) {
        drawMaze();
        if (kbhit()) {
            char move = getchar();
            Position newPacman = pacman; // Preserve current position
            
            switch (move) {
                case 'w': newPacman.y--; break; // Up
                case 'd': newPacman.x++; break; // Right
                case 's': newPacman.y++; break; // Down
                case 'a': newPacman.x--; break; // Left
            }

            if (maze[newPacman.y][newPacman.x] != '#' && 
                newPacman.x >= 0 && newPacman.x < WIDTH && 
                newPacman.y >= 0 && newPacman.y < HEIGHT) {
                pacman = newPacman;
                updateGame();
            }
        }

        moveGhosts();
        usleep(100000); // Sleep for 100 milliseconds
    }

    printf("Game Over! Your final score was: %d\n", score);
    return 0;
}