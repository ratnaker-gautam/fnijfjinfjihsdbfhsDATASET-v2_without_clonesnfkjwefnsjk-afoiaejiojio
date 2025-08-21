//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 3
#define DOT_COUNT 5

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x[GHOST_COUNT];
int ghost_y[GHOST_COUNT];
int score = 0;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    /* Place the Pac-Man */
    pacman_x = HEIGHT / 2;
    pacman_y = WIDTH / 2;
    grid[pacman_x][pacman_y] = 'P';

    /* Place the dots */
    for (int i = 0; i < DOT_COUNT; i++) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (grid[x][y] != ' ');

        grid[x][y] = '.';
    }

    /* Place the ghosts */
    for (int i = 0; i < GHOST_COUNT; i++) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (grid[x][y] != ' ');

        ghost_x[i] = x;
        ghost_y[i] = y;
        grid[x][y] = 'G';
    }
}

void print_grid() {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

void move_pacman(int dx, int dy) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;

    if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
        if (grid[new_x][new_y] == '.') {
            score += 10; // Collect a dot
        } else if (grid[new_x][new_y] == 'G') {
            printf("Game Over! You were caught by a ghost!\n");
            exit(0);
        }

        // Move Pac-Man
        grid[pacman_x][pacman_y] = ' ';
        pacman_x = new_x;
        pacman_y = new_y;
        grid[pacman_x][pacman_y] = 'P';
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

char getch(void) {
    return getchar();
}

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int direction = rand() % 4;
        int new_x = ghost_x[i], new_y = ghost_y[i];
        
        if (direction == 0 && new_x > 0) new_x--; // Move up
        else if (direction == 1 && new_x < HEIGHT - 1) new_x++; // Move down
        else if (direction == 2 && new_y > 0) new_y--; // Move left
        else if (direction == 3 && new_y < WIDTH - 1) new_y++; // Move right
        
        if (grid[new_x][new_y] != 'P') {
            grid[ghost_x[i]][ghost_y[i]] = ' '; // Clear old ghost position
            ghost_x[i] = new_x;
            ghost_y[i] = new_y;
            grid[ghost_x[i]][ghost_y[i]] = 'G'; // Set new ghost position
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    
    while (1) {
        print_grid();
        if (kbhit()) {
            char move = getch();
            if (move == 'w') move_pacman(-1, 0); // Up
            else if (move == 's') move_pacman(1, 0); // Down
            else if (move == 'a') move_pacman(0, -1); // Left
            else if (move == 'd') move_pacman(0, 1); // Right
        }

        move_ghosts();
        usleep(200000); // Sleep for 200 ms
    }

    return 0;
}