//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pacManX, pacManY;
int ghostX, ghostY;
int score = 0;

// Function prototypes
void initialize();
void draw();
void update();
int kbhit();
char getch();
void moveGhost();

int main() {
    initialize();
    while (1) {
        draw();
        update();
        if (grid[pacManY][pacManX] == '.') {
            grid[pacManY][pacManX] = ' ';  // eat pellet
            score++;
        }
        moveGhost();
        if (pacManX == ghostX && pacManY == ghostY) {
            printf("Game Over! Your score: %d\n", score);
            break;
        }
        usleep(200000); // Sleep for 200 milliseconds
    }
    return 0;
}

void initialize() {
    // Clear the grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (x % 2 == 0 && y % 2 == 0) ? '#' : ' ';
        }
    }
    // Place pellets
    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            if (grid[y][x] == ' ') {
                grid[y][x] = '.';
            }
        }
    }
    pacManX = 1;
    pacManY = 1;
    grid[pacManY][pacManX] = 'P';

    // Place ghost
    ghostX = WIDTH - 2;
    ghostY = HEIGHT - 2;
    grid[ghostY][ghostX] = 'G';
}

void draw() {
    system("clear"); // clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

void update() {
    char ch;
    if (kbhit()) {
        ch = getch();
        // Clear current position
        grid[pacManY][pacManX] = ' ';
        switch (ch) {
            case 'w': // move up
                if (pacManY > 0)
                    pacManY--;
                break;
            case 's': // move down
                if (pacManY < HEIGHT - 1)
                    pacManY++;
                break;
            case 'a': // move left
                if (pacManX > 0)
                    pacManX--;
                break;
            case 'd': // move right
                if (pacManX < WIDTH - 1)
                    pacManX++;
                break;
        }
        // Update the grid with the new position
        grid[pacManY][pacManX] = 'P';
    }
}

void moveGhost() {
    // Move ghost randomly
    int direction = rand() % 4;
    if (direction == 0 && ghostY > 0)     // up
        ghostY--;
    else if (direction == 1 && ghostY < HEIGHT - 1) // down
        ghostY++;
    else if (direction == 2 && ghostX > 0) // left
        ghostX--;
    else if (direction == 3 && ghostX < WIDTH - 1) // right
        ghostX++;
    // Update ghost's position on grid
    grid[ghostY][ghostX] = 'G';
}

int kbhit() {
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

char getch() {
    char buf = 0;
    struct termios old = {0};
    if(tcgetattr(0, &old) < 0)
        perror ("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &old);
    if(read(0, &buf, 1) < 0)
        perror ("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &old);
    return (buf);
}