//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    bool alive;
} Ghost;

typedef struct {
    Position pos;
    int score;
} Pacman;

char grid[HEIGHT][WIDTH];
Pacman pacman;
Ghost ghosts[MAX_GHOSTS];
int ghost_count = 3; // Number of ghosts in the game

void initializeGrid() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    // Create walls
    for(int i = 0; i < HEIGHT; i++) {
        grid[i][0] = '#'; // Left wall
        grid[i][WIDTH - 1] = '#'; // Right wall
    }
    for(int j = 0; j < WIDTH; j++) {
        grid[0][j] = '#'; // Top wall
        grid[HEIGHT - 1][j] = '#'; // Bottom wall
    }

    // Place Pacman
    pacman.pos.x = 1;
    pacman.pos.y = 1;
    grid[pacman.pos.y][pacman.pos.x] = 'P';

    // Place ghosts
    for(int i = 0; i < ghost_count; i++) {
        ghosts[i].pos.x = (rand() % (WIDTH - 2)) + 1;
        ghosts[i].pos.y = (rand() % (HEIGHT - 2)) + 1;
        ghosts[i].alive = true;
        grid[ghosts[i].pos.y][ghosts[i].pos.x] = 'G'; // G for Ghost
    }
}

void displayGrid() {
    printf("\033[H\033[J"); // Clear screen
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", pacman.score);
}

bool kbhit() {
    struct termios oldt, newt;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return true;
    }
    return false;
}

char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    return ch;
}

void movePacman(char direction) {
    int new_x = pacman.pos.x;
    int new_y = pacman.pos.y;

    if(direction == 'w') new_y--; // Up
    else if(direction == 's') new_y++; // Down
    else if(direction == 'a') new_x--; // Left
    else if(direction == 'd') new_x++; // Right

    // Check boundaries and walls
    if(grid[new_y][new_x] != '#') {
        // Move Pacman
        grid[pacman.pos.y][pacman.pos.x] = ' ';
        pacman.pos.x = new_x;
        pacman.pos.y = new_y;
        grid[pacman.pos.y][pacman.pos.x] = 'P';
        pacman.score++; // Increment score on move
    }
}

void moveGhosts() {
    for(int i = 0; i < ghost_count; i++) {
        if(ghosts[i].alive) {
            int move_dir = rand() % 4; // Random movement
            int new_x = ghosts[i].pos.x;
            int new_y = ghosts[i].pos.y;

            if(move_dir == 0) new_y--; // Up
            else if(move_dir == 1) new_y++; // Down
            else if(move_dir == 2) new_x--; // Left
            else if(move_dir == 3) new_x++; // Right

            if(grid[new_y][new_x] != '#' && (new_x != pacman.pos.x || new_y != pacman.pos.y)) {
                grid[ghosts[i].pos.y][ghosts[i].pos.x] = ' ';
                ghosts[i].pos.x = new_x;
                ghosts[i].pos.y = new_y;
                grid[ghosts[i].pos.y][ghosts[i].pos.x] = 'G';
            }
        }
    }
}

bool checkGameOver() {
    for(int i = 0; i < ghost_count; i++) {
        if(ghosts[i].alive && ghosts[i].pos.x == pacman.pos.x && ghosts[i].pos.y == pacman.pos.y) {
            return true;
        }
    }
    return false;
}

int main() {
    srand(time(NULL));
    initializeGrid();

    while(true) {
        displayGrid();
        if(kbhit()) {
            char c = getch();
            if(c == 'q') break; // Quit
            movePacman(c);
        }

        moveGhosts();
        if(checkGameOver()) {
            displayGrid();
            printf("Game Over! Your final score: %d\n", pacman.score);
            break;
        }

        usleep(100000); // Game speed control
    }

    return 0;
}