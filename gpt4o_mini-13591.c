//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAXFOOD 20

char grid[HEIGHT][WIDTH];
int pacman_x = 1, pacman_y = 1;
int food_count = MAXFOOD;
int score = 0;

void initGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                grid[y][x] = '#'; // Wall
            } else {
                grid[y][x] = ' '; // Empty space
            }
        }
    }

    // Place food randomly
    for (int i = 0; i < MAXFOOD; i++) {
        int food_x = rand() % (WIDTH - 2) + 1;
        int food_y = rand() % (HEIGHT - 2) + 1;
        while (grid[food_y][food_x] != ' ') {
            food_x = rand() % (WIDTH - 2) + 1;
            food_y = rand() % (HEIGHT - 2) + 1;
        }
        grid[food_y][food_x] = '.'; // Food
    }
}

void displayGrid() {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman_x && y == pacman_y) {
                printf("P");
            } else {
                printf("%c", grid[y][x]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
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

void movePacman(int dx, int dy) {
    if (grid[pacman_y + dy][pacman_x + dx] != '#') {
        pacman_x += dx;
        pacman_y += dy;

        // Check for food
        if (grid[pacman_y][pacman_x] == '.') {
            score++;
            grid[pacman_y][pacman_x] = ' '; // Remove food
        }
    }
}

int main() {
    srand(time(NULL));
    initGrid();

    while (1) {
        displayGrid();
        if (kbhit()) {
            char c = getchar();

            if (c == 'w') movePacman(0, -1); // Up
            else if (c == 's') movePacman(0, 1); // Down
            else if (c == 'a') movePacman(-1, 0); // Left
            else if (c == 'd') movePacman(1, 0); // Right
            else if (c == 'q') break; // Quit
        }
        usleep(100000); // Sleep for a while
    }

    return 0;
}