//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2
#define EMPTY ' '
#define WALL '#'
#define PACMAN 'P'
#define DOT '.'
#define GHOST 'G'
#define MAX_DOTS 30

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int score = 0;

struct Ghost {
    int x, y;
};
struct Ghost ghosts[GHOST_COUNT];

void setup() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL;
            } else {
                grid[i][j] = (rand() % 10 < 8) ? DOT : EMPTY;
            }
        }
    }
    pacman_x = HEIGHT / 2;
    pacman_y = WIDTH / 2;
    grid[pacman_x][pacman_y] = PACMAN;

    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i].x = rand() % (HEIGHT - 2) + 1;
        ghosts[i].y = rand() % (WIDTH - 2) + 1;
        while (grid[ghosts[i].x][ghosts[i].y] != EMPTY) {
            ghosts[i].x = rand() % (HEIGHT - 2) + 1;
            ghosts[i].y = rand() % (WIDTH - 2) + 1;
        }
        grid[ghosts[i].x][ghosts[i].y] = GHOST;
    }
}

void print_grid() {
    system("clear");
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

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int direction = rand() % 4; // Random direction
        int new_x = ghosts[i].x, new_y = ghosts[i].y;

        if (direction == 0 && grid[new_x - 1][new_y] != WALL) new_x--;           // Up
        else if (direction == 1 && grid[new_x + 1][new_y] != WALL) new_x++;    // Down
        else if (direction == 2 && grid[new_x][new_y - 1] != WALL) new_y--;      // Left
        else if (direction == 3 && grid[new_x][new_y + 1] != WALL) new_y++;      // Right

        if (grid[new_x][new_y] == PACMAN) {
            printf("GAME OVER! You got caught!\n");
            exit(0);
        }

        grid[ghosts[i].x][ghosts[i].y] = EMPTY; // Clear old position
        ghosts[i].x = new_x; 
        ghosts[i].y = new_y;
        grid[ghosts[i].x][ghosts[i].y] = GHOST; // Update new position
    }
}

void move_pacman(char direction) {
    int new_x = pacman_x, new_y = pacman_y;

    if (direction == 'w' && grid[new_x - 1][new_y] != WALL) new_x--; // Up
    else if (direction == 's' && grid[new_x + 1][new_y] != WALL) new_x++; // Down
    else if (direction == 'a' && grid[new_x][new_y - 1] != WALL) new_y--; // Left
    else if (direction == 'd' && grid[new_x][new_y + 1] != WALL) new_y++; // Right

    if (grid[new_x][new_y] == DOT) {
        score++;
    }

    if (grid[new_x][new_y] == GHOST) {
        printf("GAME OVER! You got caught!\n");
        exit(0);
    }

    grid[pacman_x][pacman_y] = EMPTY; // Clear old position
    pacman_x = new_x;
    pacman_y = new_y;
    grid[pacman_x][pacman_y] = PACMAN; // Update new position
}

int main() {
    srand(time(NULL));
    setup();

    while (1) {
        print_grid();
        move_ghosts();
        
        if (kbhit()) {
            char ch = getchar();
            move_pacman(ch);
        }

        usleep(200000);
    }
    return 0;
}