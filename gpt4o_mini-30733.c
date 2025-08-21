//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 3

typedef struct {
    int x, y;
} Position;

char map[HEIGHT][WIDTH + 1] = {
    "###################",
    "#..........#.....#",
    "#.#####.###.###.#",
    "#........#..#...#",
    "######.###.#####.#",
    "#..........#.....#",
    "##############.#.#",
    "#..............#.#",
    "#..##.###.####..#.#",
    "###################"
};

Position pacman;
Position ghosts[GHOSTS];
int score = 0;

// Function to clear the terminal screen
void clearScreen() {
    printf("\033[H\033[J");
}

// Function to set up terminal for non-blocking input
void enableRawMode() {
    struct termios raw;

    tcgetattr(0, &raw);
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSAFLUSH, &raw);
}

// Function to check for keyboard input
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int more = 0;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    if (read(0, &ch, 1) != -1) {
        more = 1;
    }

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    return more;
}

// Function to initialize positions
void initGame() {
    pacman.x = 1;
    pacman.y = 1;

    for (int i = 0; i < GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
    }
}

// Function to draw the game state
void draw() {
    clearScreen();
    printf("Score: %d\n", score);
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", map[y]);
    }
    printf("P");
    printf("\n");
}

// Function to move the pacman
void movePacman(int dx, int dy) {
    int newX = pacman.x + dx;
    int newY = pacman.y + dy;

    if (map[newY][newX] != '#') {
        pacman.x = newX;
        pacman.y = newY;

        if (map[newY][newX] == '.') {
            score++;
            map[newY][newX] = ' ';
        }
    }
}

// Main game loop
void gameLoop() {
    while (1) {
        draw();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'q') break;
            if (ch == 'w') movePacman(0, -1);
            if (ch == 's') movePacman(0, 1);
            if (ch == 'a') movePacman(-1, 0);
            if (ch == 'd') movePacman(1, 0);
        }
        usleep(100000); // Sleep for 100ms
    }
}

int main() {
    enableRawMode();
    initGame();
    gameLoop();
    return 0;
}