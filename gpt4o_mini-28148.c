//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 3
#define DOTS 10

typedef struct {
    int x;
    int y;
} Entity;

char grid[HEIGHT][WIDTH];
Entity pacman;
Entity ghosts[GHOSTS];
int dotsRemaining = DOTS;
int gameOver = 0;

void initGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ' ';
        }
    }
}

void placeDots() {
    for (int i = 0; i < DOTS; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (grid[y][x] != ' ');
        grid[y][x] = '.';
    }
}

void placePacman() {
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;
}

void placeGhosts() {
    for (int i = 0; i < GHOSTS; i++) {
        ghosts[i].x = rand() % WIDTH;
        ghosts[i].y = rand() % HEIGHT;
    }
}

void drawGrid() {
    system("clear"); // For clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("P");
            } else {
                int isGhost = 0;
                for (int i = 0; i < GHOSTS; i++) {
                    if (ghosts[i].x == x && ghosts[i].y == y) {
                        printf("G");
                        isGhost = 1;
                        break;
                    }
                }
                if (!isGhost) {
                    printf("%c", grid[y][x]);
                }
            }
        }
        printf("\n");
    }
    printf("Dots remaining: %d\n", dotsRemaining);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    return (c != EOF) ? c : -1;
}

void moveEntity(Entity* entity, int dx, int dy) {
    int newX = entity->x + dx;
    int newY = entity->y + dy;
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        entity->x = newX;
        entity->y = newY;
    }
}

void checkCollisions() {
    for (int i = 0; i < GHOSTS; i++) {
        if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
            gameOver = 1;
        }
    }
}

void collectDots() {
    if (grid[pacman.y][pacman.x] == '.') {
        grid[pacman.y][pacman.x] = ' ';
        dotsRemaining--;
        if (dotsRemaining <= 0) {
            gameOver = 1;
        }
    }
}

void moveGhosts() {
    for (int i = 0; i < GHOSTS; i++) {
        int direction = rand() % 4;
        switch (direction) {
            case 0: moveEntity(&ghosts[i], 0, -1); break;
            case 1: moveEntity(&ghosts[i], 0, 1); break;
            case 2: moveEntity(&ghosts[i], -1, 0); break;
            case 3: moveEntity(&ghosts[i], 1, 0); break;
        }
    }
}

int main() {
    srand(time(NULL));
    initGrid();
    placeDots();
    placePacman();
    placeGhosts();

    while (!gameOver) {
        drawGrid();
        if (kbhit() > 0) {
            char input = getchar();
            switch (input) {
                case 'w': moveEntity(&pacman, 0, -1); break;
                case 's': moveEntity(&pacman, 0, 1); break;
                case 'a': moveEntity(&pacman, -1, 0); break;
                case 'd': moveEntity(&pacman, 1, 0); break;
            }
        }
        collectDots();
        moveGhosts();
        checkCollisions();
        usleep(100000); // Sleep 100ms for game speed
    }
    printf("Game Over!\n");
    return 0;
}