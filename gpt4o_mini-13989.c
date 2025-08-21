//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 4

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    bool alive;
} Ghost;

void initialize_game(char grid[HEIGHT][WIDTH], Position *pacman, Ghost ghosts[GHOST_COUNT]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = ' ';

    pacman->x = WIDTH / 2;
    pacman->y = HEIGHT / 2;
    grid[pacman->y][pacman->x] = 'P';

    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i].alive = true;
        ghosts[i].pos.x = rand() % WIDTH;
        ghosts[i].pos.y = rand() % HEIGHT;
        grid[ghosts[i].pos.y][ghosts[i].pos.x] = 'G';
    }
}

void display_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void move_pacman(Position *pacman, char direction) {
    switch (direction) {
        case 'w': pacman->y = (pacman->y - 1 + HEIGHT) % HEIGHT; break; // Up
        case 's': pacman->y = (pacman->y + 1) % HEIGHT; break; // Down
        case 'a': pacman->x = (pacman->x - 1 + WIDTH) % WIDTH; break; // Left
        case 'd': pacman->x = (pacman->x + 1) % WIDTH; break; // Right
    }
}

void move_ghosts(Ghost ghosts[GHOST_COUNT], char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (ghosts[i].alive) {
            grid[ghosts[i].pos.y][ghosts[i].pos.x] = ' '; // Clear previous position
            ghosts[i].pos.x += (rand() % 3) - 1; // Move ghost randomly
            ghosts[i].pos.y += (rand() % 3) - 1;

            // Ensure ghosts stay within bounds
            ghosts[i].pos.x = (ghosts[i].pos.x + WIDTH) % WIDTH;
            ghosts[i].pos.y = (ghosts[i].pos.y + HEIGHT) % HEIGHT;

            grid[ghosts[i].pos.y][ghosts[i].pos.x] = 'G'; // Update new position
        }
    }
}

bool check_collision(Position pacman, Ghost ghosts[GHOST_COUNT]) {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (ghosts[i].alive && ghosts[i].pos.x == pacman.x && ghosts[i].pos.y == pacman.y) {
            return true; // Collision with ghost
        }
    }
    return false; // No collision
}

int main() {
    srand(time(NULL));
    char grid[HEIGHT][WIDTH];
    Position pacman;
    Ghost ghosts[GHOST_COUNT];

    initialize_game(grid, &pacman, ghosts);
    
    while (true) {
        system("clear"); // Clear screen for Linux
        display_grid(grid);

        char input;
        printf("Use W (up), A (left), S (down), D (right) to move: ");
        scanf(" %c", &input);

        move_pacman(&pacman, input);

        // Update Pac-Man's position on the grid
        for (int i = 0; i < HEIGHT; i++)
            for (int j = 0; j < WIDTH; j++)
                if (grid[i][j] == 'P')
                    grid[i][j] = ' ';
        grid[pacman.y][pacman.x] = 'P';

        move_ghosts(ghosts, grid);

        if (check_collision(pacman, ghosts)) {
            printf("Oh no! Pac-Man was caught by a ghost! Game Over!\n");
            break;
        }
    }

    return 0;
}