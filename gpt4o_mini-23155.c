//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 3

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int score = 0;
int game_running = 1;

typedef struct {
    int x, y;
} Ghost;

Ghost ghosts[GHOSTS];

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    // Place Pac-Man
    pacman_x = 1;
    pacman_y = 1;
    grid[pacman_y][pacman_x] = 'P';

    // Place points
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == ' ' && (i != pacman_y || j != pacman_x) && rand() % 5 == 0) {
                grid[i][j] = '.';
            }
        }
    }

    // Spawn ghosts
    for (int i = 0; i < GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
        grid[ghosts[i].y][ghosts[i].x] = 'G';
    }
}

void draw_grid() {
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

void update_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        int direction = rand() % 4;
        int old_x = ghosts[i].x;
        int old_y = ghosts[i].y;

        if (direction == 0 && ghosts[i].x > 0)      ghosts[i].x--; // Move left
        else if (direction == 1 && ghosts[i].x < WIDTH - 1)   ghosts[i].x++; // Move right
        else if (direction == 2 && ghosts[i].y > 0)      ghosts[i].y--; // Move up
        else if (direction == 3 && ghosts[i].y < HEIGHT - 1) ghosts[i].y++; // Move down

        // Check for collision with Pac-Man
        if (ghosts[i].x == pacman_x && ghosts[i].y == pacman_y) {
            game_running = 0; // Game over!
        }

        // If the ghost moves into Pac-Man's previous position, make sure it doesn't overwrite the point
        if (grid[ghosts[i].y][ghosts[i].x] == 'P') {
            ghosts[i].x = old_x;
            ghosts[i].y = old_y; 
        } else {
            grid[old_y][old_x] = ' '; // Clear old position
            grid[ghosts[i].y][ghosts[i].x] = 'G'; // New position
        }
    }
}

void move_pacman(char direction) {
    int old_x = pacman_x;
    int old_y = pacman_y;

    if (direction == 'w' && pacman_y > 0) pacman_y--;              // Move up
    else if (direction == 's' && pacman_y < HEIGHT - 1) pacman_y++; // Move down
    else if (direction == 'a' && pacman_x > 0) pacman_x--;         // Move left
    else if (direction == 'd' && pacman_x < WIDTH - 1) pacman_x++; // Move right

    // Collect point
    if (grid[pacman_y][pacman_x] == '.') {
        score++;
    }

    grid[old_y][old_x] = ' '; // Clear old position
    grid[pacman_y][pacman_x] = 'P'; // Update new position
}

int main() {
    srand(time(NULL));
    initialize_grid();

    while (game_running) {
        draw_grid();
        update_ghosts();

        if (kbhit()) {
            char input = getchar();
            move_pacman(input);
        }
        usleep(200000); // Sleep to make game playable
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}