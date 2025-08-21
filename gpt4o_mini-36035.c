//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Ghost;

char grid[HEIGHT][WIDTH];
Position player;
Ghost ghosts[MAX_GHOSTS];
int score = 0;
int game_running = 1;

void initialize_game() {
    // Initialize grid with walls and empty spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Walls
            } else {
                grid[i][j] = ' '; // Empty spaces
            }
        }
    }

    // Initialize player position
    player.x = 1;
    player.y = 1;
    grid[player.y][player.x] = 'P'; // Player

    // Initialize ghosts
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].pos.x = rand() % (WIDTH - 2) + 1;
        ghosts[i].pos.y = rand() % (HEIGHT - 2) + 1;
        ghosts[i].alive = 1;
        grid[ghosts[i].pos.y][ghosts[i].pos.x] = 'G'; // Ghost
    }
}

void display_grid() {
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
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void move_ghosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].alive) {
            int direction = rand() % 4; // Random direction for simplicity
            int newX = ghosts[i].pos.x;
            int newY = ghosts[i].pos.y;

            if (direction == 0 && grid[newY - 1][newX] != '#') // Up
                newY--;
            else if (direction == 1 && grid[newY + 1][newX] != '#') // Down
                newY++;
            else if (direction == 2 && grid[newY][newX - 1] != '#') // Left
                newX--;
            else if (direction == 3 && grid[newY][newX + 1] != '#') // Right
                newX++;

            if (grid[newY][newX] == 'P') {
                game_running = 0; // Player caught by ghost
            }
            ghosts[i].pos.x = newX;
            ghosts[i].pos.y = newY;
            grid[newY][newX] = 'G'; // Update ghost position
        }
    }
}

void move_player(char input) {
    grid[player.y][player.x] = ' '; // Clear current position
    switch (input) {
        case 'w': if (grid[player.y - 1][player.x] != '#') player.y--; break; // Up
        case 's': if (grid[player.y + 1][player.x] != '#') player.y++; break; // Down
        case 'a': if (grid[player.y][player.x - 1] != '#') player.x--; break; // Left
        case 'd': if (grid[player.y][player.x + 1] != '#') player.x++; break; // Right
    }
    grid[player.y][player.x] = 'P'; // Update player position
}

int main() {
    srand(time(NULL));
    initialize_game();

    while (game_running) {
        display_grid();
        if (kbhit()) {
            char input = getchar();
            move_player(input);
        }
        move_ghosts();
        usleep(200000); // Small delay for movement speed
    }

    printf("Game Over! Your final score: %d\n", score);
    return 0;
}