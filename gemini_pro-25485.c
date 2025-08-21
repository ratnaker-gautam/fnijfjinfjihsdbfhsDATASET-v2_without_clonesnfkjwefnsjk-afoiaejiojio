//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 28
#define PACMAN_START_POS 140
#define GHOST_START_POS 264
#define NUM_GHOSTS 4
#define NUM_PELLETS 244

typedef struct {
    int x, y;
    bool alive;
} Entity;

char grid[GRID_SIZE][GRID_SIZE];
Entity pacman, ghosts[NUM_GHOSTS];
int pellets_remaining;

void init_game() {
    // Initialize grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = ' ';
        }
    }
    
    // Initialize walls
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[0][i] = grid[GRID_SIZE - 1][i] = grid[i][0] = grid[i][GRID_SIZE - 1] = '#';
    }
    for (int i = 3; i < 10; i++) {
        grid[i][3] = grid[i][GRID_SIZE - 4] = '#';
    }
    for (int i = 13; i < 22; i++) {
        grid[i][3] = grid[i][GRID_SIZE - 4] = '#';
    }
    for (int i = 3; i < GRID_SIZE - 3; i += 2) {
        grid[6][i] = grid[GRID_SIZE - 7][i] = '#';
    }
    for (int i = 11; i < 18; i++) {
        grid[i][10] = grid[i][GRID_SIZE - 11] = '#';
    }
    
    // Initialize pacman
    pacman.x = 14;
    pacman.y = 14;
    grid[pacman.y][pacman.x] = '☺';
    
    // Initialize ghosts
    ghosts[0].x = 13;
    ghosts[0].y = 11;
    grid[ghosts[0].y][ghosts[0].x] = '☻';
    ghosts[1].x = 14;
    ghosts[1].y = 11;
    grid[ghosts[1].y][ghosts[1].x] = '☻';
    ghosts[2].x = 15;
    ghosts[2].y = 11;
    grid[ghosts[2].y][ghosts[2].x] = '☻';
    ghosts[3].x = 16;
    ghosts[3].y = 11;
    grid[ghosts[3].y][ghosts[3].x] = '☻';
    
    // Initialize pellets
    pellets_remaining = NUM_PELLETS;
    for (int i = 1; i < GRID_SIZE - 1; i++) {
        for (int j = 1; j < GRID_SIZE - 1; j++) {
            if (grid[i][j] != '#') {
                grid[i][j] = '·';
            }
        }
    }
}

void move_pacman(int dx, int dy) {
    int next_x = pacman.x + dx;
    int next_y = pacman.y + dy;
    
    if (grid[next_y][next_x] != '#') {
        grid[pacman.y][pacman.x] = ' ';
        pacman.x = next_x;
        pacman.y = next_y;
        grid[pacman.y][pacman.x] = '☺';
        
        if (grid[pacman.y][pacman.x] == '·') {
            pellets_remaining--;
            grid[pacman.y][pacman.x] = ' ';
        }
    }
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        if (ghosts[i].alive) {
            int dx = pacman.x - ghosts[i].x;
            int dy = pacman.y - ghosts[i].y;
            
            if (abs(dx) > abs(dy)) {
                if (dx > 0) {
                    dx = 1;
                } else {
                    dx = -1;
                }
                dy = 0;
            } else {
                if (dy > 0) {
                    dy = 1;
                } else {
                    dy = -1;
                }
                dx = 0;
            }
            
            int next_x = ghosts[i].x + dx;
            int next_y = ghosts[i].y + dy;
            
            if (grid[next_y][next_x] != '#') {
                grid[ghosts[i].y][ghosts[i].x] = ' ';
                ghosts[i].x = next_x;
                ghosts[i].y = next_y;
                grid[ghosts[i].y][ghosts[i].x] = '☻';
                
                if (ghosts[i].x == pacman.x && ghosts[i].y == pacman.y) {
                    pacman.alive = false;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    init_game();
    
    while (pacman.alive && pellets_remaining > 0) {
        // Get user input
        int dx = 0, dy = 0;
        switch (getchar()) {
            case 'w':
                dy = -1;
                break;
            case 'a':
                dx = -1;
                break;
            case 's':
                dy = 1;
                break;
            case 'd':
                dx = 1;
                break;
            default:
                break;
        }
        
        // Move pacman
        move_pacman(dx, dy);
        
        // Move ghosts
        move_ghosts();
        
        // Print grid
        print_grid();
        
        // Sleep for a bit
        usleep(100000);
    }
    
    if (pacman.alive) {
        printf("You win!\n");
    } else {
        printf("You lose!\n");
    }
    
    return 0;
}