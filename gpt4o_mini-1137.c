//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h> 
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 3

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_positions[MAX_GHOSTS][2];
int score = 0;

void initialize_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1)
                grid[y][x] = '#'; // Wall
            else
                grid[y][x] = '.'; // Dot
        }
    }
}

void place_pacman() {
    pacman_x = 1;
    pacman_y = 1;
    grid[pacman_y][pacman_x] = 'P'; // Pac-Man
}

void place_ghosts() {
    srand(time(NULL));
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghost_positions[i][0] = rand() % (HEIGHT - 2) + 1; // y
        ghost_positions[i][1] = rand() % (WIDTH - 2) + 1; // x
        grid[ghost_positions[i][0]][ghost_positions[i][1]] = 'G'; // Ghost
    }
}

void display_grid() {
    system("clear"); // Clear screen for refreshing grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", grid[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

bool is_ghost(int x, int y) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghost_positions[i][0] == y && ghost_positions[i][1] == x) {
            return true;
        }
    }
    return false;
}

void move_ghosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        int direction = rand() % 4;
        int new_y = ghost_positions[i][0];
        int new_x = ghost_positions[i][1];

        switch (direction) {
            case 0: new_y--; break; // Up
            case 1: new_x++; break; // Right
            case 2: new_y++; break; // Down
            case 3: new_x--; break; // Left
        }

        if (new_y > 0 && new_y < HEIGHT - 1 && new_x > 0 && new_x < WIDTH - 1) {
            grid[ghost_positions[i][0]][ghost_positions[i][1]] = '.'; // Clear old position
            ghost_positions[i][0] = new_y;
            ghost_positions[i][1] = new_x;
            grid[new_y][new_x] = 'G'; // Place ghost in new position
        }
    }
}

int main() {
    initialize_grid();
    place_pacman();
    place_ghosts();
    
    char move;
    while (true) {
        display_grid();
        printf("Move (WASD): ");
        scanf(" %c", &move);
        
        int new_x = pacman_x;
        int new_y = pacman_y;

        switch (move) {
            case 'w': new_y--; break; // Up
            case 'a': new_x--; break; // Left
            case 's': new_y++; break; // Down
            case 'd': new_x++; break; // Right
            default: continue; // Invalid input
        }

        if (new_x < 1 || new_x >= WIDTH - 1 || new_y < 1 || new_y >= HEIGHT - 1) {
            printf("Hit the wall! Try another direction!\n");
            continue;
        }

        // Check if Pac-Man is eating a dot
        if (grid[new_y][new_x] == '.') {
            score++;
        }

        // Check for ghost collision
        if (is_ghost(new_x, new_y)) {
            printf("Oh no! Pac-Man got caught by a ghost! Game Over!\n");
            break;
        }

        // Update grid
        grid[pacman_y][pacman_x] = '.'; // Clear old position
        pacman_x = new_x;
        pacman_y = new_y;
        grid[pacman_y][pacman_x] = 'P'; // Place Pac-Man in new position

        move_ghosts();
    }

    return 0;
}