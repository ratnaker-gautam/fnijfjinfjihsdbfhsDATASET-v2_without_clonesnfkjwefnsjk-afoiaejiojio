//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 3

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

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    
    pacman.x = 1;
    pacman.y = 1;
    grid[pacman.y][pacman.x] = 'P';

    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].position.x = rand() % (WIDTH - 2) + 1;
        ghosts[i].position.y = rand() % (HEIGHT - 2) + 1;
        ghosts[i].alive = 1;
        grid[ghosts[i].position.y][ghosts[i].position.x] = 'G';
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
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

void movePacman(char direction) {
    grid[pacman.y][pacman.x] = ' ';
    if (direction == 'w' && pacman.y > 0) pacman.y--;
    else if (direction == 's' && pacman.y < HEIGHT - 1) pacman.y++;
    else if (direction == 'a' && pacman.x > 0) pacman.x--;
    else if (direction == 'd' && pacman.x < WIDTH - 1) pacman.x++;
    grid[pacman.y][pacman.x] = 'P';
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].alive) {
            grid[ghosts[i].position.y][ghosts[i].position.x] = ' ';
            int move = rand() % 4;
            if (move == 0 && ghosts[i].position.y > 0) ghosts[i].position.y--;
            else if (move == 1 && ghosts[i].position.y < HEIGHT - 1) ghosts[i].position.y++;
            else if (move == 2 && ghosts[i].position.x > 0) ghosts[i].position.x--;
            else if (move == 3 && ghosts[i].position.x < WIDTH - 1) ghosts[i].position.x++;
            grid[ghosts[i].position.y][ghosts[i].position.x] = 'G';

            // Check if a ghost caught Pac-Man
            if (ghosts[i].position.x == pacman.x && ghosts[i].position.y == pacman.y) {
                ghosts[i].alive = 0;  // For simplicity, ghosts disappear on encounter
                grid[ghosts[i].position.y][ghosts[i].position.x] = ' '; // Clear ghost from grid
            }
        }
    }
}

int main() {
    srand(time(0));
    initGrid();

    while (1) {
        system("clear");
        printGrid();
        if (kbhit()) {
            char input = getchar();
            if (input == 'q') break;
            movePacman(input);
        }
        moveGhosts();
        usleep(200000); // Game speed control
    }

    printf("Game Over! Thanks for playing!\n");
    return 0;
}