//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 5

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int alive;
} Ghost;

char grid[HEIGHT][WIDTH];
Point pacman;
Ghost ghosts[MAX_GHOSTS];
int ghostCount = 1;

// Function prototypes
void initialize();
void draw();
void update();
void handleInput();
int kbhit();
char getch();
void gameOver();
void spawnGhosts();

int main() {
    initialize();
    spawnGhosts();

    while (1) {
        draw();
        handleInput();
        update();
        usleep(100000); // Delay to control the game speed
    }

    return 0;
}

void initialize() {
    memset(grid, ' ', sizeof(grid));
    pacman.x = 1;
    pacman.y = 1;
    grid[pacman.y][pacman.x] = 'P';
}

void draw() {
    system("clear"); // Clear terminal screen

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

void update() {
    // Update ghost positions
    for (int i = 0; i < ghostCount; i++) {
        if (ghosts[i].alive) {
            int moveDirection = rand() % 4; // Random movement
            switch (moveDirection) {
                case 0: // Up
                    ghosts[i].position.y = (ghosts[i].position.y > 0) ? ghosts[i].position.y - 1 : ghosts[i].position.y;
                    break;
                case 1: // Down
                    ghosts[i].position.y = (ghosts[i].position.y < HEIGHT - 1) ? ghosts[i].position.y + 1 : ghosts[i].position.y;
                    break;
                case 2: // Left
                    ghosts[i].position.x = (ghosts[i].position.x > 0) ? ghosts[i].position.x - 1 : ghosts[i].position.x;
                    break;
                case 3: // Right
                    ghosts[i].position.x = (ghosts[i].position.x < WIDTH - 1) ? ghosts[i].position.x + 1 : ghosts[i].position.x;
                    break;
            }
            grid[ghosts[i].position.y][ghosts[i].position.x] = 'G'; // Update ghost position
        }
        
        // Check collision with Pac-Man
        if (pacman.x == ghosts[i].position.x && pacman.y == ghosts[i].position.y) {
            gameOver();
        }
    }
}

void handleInput() {
    if (kbhit()) {
        char ch = getch();
        grid[pacman.y][pacman.x] = ' '; // Clear previous position

        switch (ch) {
            case 'w': pacman.y = (pacman.y > 0) ? pacman.y - 1 : pacman.y; break; // Move up
            case 's': pacman.y = (pacman.y < HEIGHT - 1) ? pacman.y + 1 : pacman.y; break; // Move down
            case 'a': pacman.x = (pacman.x > 0) ? pacman.x - 1 : pacman.x; break; // Move left
            case 'd': pacman.x = (pacman.x < WIDTH - 1) ? pacman.x + 1 : pacman.x; break; // Move right
            case 'q': exit(0); // Quit game
        }

        grid[pacman.y][pacman.x] = 'P'; // Update Pac-Man's position
    }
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

char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0)
        perror ("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &old);
    if (read(0, &buf, 1) < 0)
        perror ("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &old);
    return (buf);
}

void gameOver() {
    printf("Game Over! Press any key to exit...\n");
    getch(); // Wait for user input
    exit(0);
}

void spawnGhosts() {
    for (int i = 0; i < ghostCount; i++) {
        ghosts[i].alive = 1;
        ghosts[i].position.x = rand() % WIDTH;
        ghosts[i].position.y = rand() % HEIGHT;
        grid[ghosts[i].position.y][ghosts[i].position.x] = 'G'; // Spawn ghost
    }
}