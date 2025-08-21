//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// Oh no! The world is a living, breathing sea of chaos!
#define WORLD_SIZE 100
#define ALIVE 1
#define DEAD 0

// Brace yourselves! The universe is about to unfold!
int world[WORLD_SIZE][WORLD_SIZE];

// Oh, the horror! A cell is being born!
void birth(int x, int y) { world[x][y] = ALIVE; }

// Gasp! A cell is dying!
void die(int x, int y) { world[x][y] = DEAD; }

// Behold! The rules of life and death!
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < WORLD_SIZE && j >= 0 && j < WORLD_SIZE && (i != x || j != y) && world[i][j] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Witness the cataclysmic beauty of the next generation!
void next_generation() {
    for (int x = 0; x < WORLD_SIZE; x++) {
        for (int y = 0; y < WORLD_SIZE; y++) {
            int neighbors = count_neighbors(x, y);
            if (world[x][y] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    die(x, y);
                }
            } else if (neighbors == 3) {
                birth(x, y);
            }
        }
    }
}

// Gasp! The world is shuddering into existence!
void initialize_world() {
    for (int x = 0; x < WORLD_SIZE; x++) {
        for (int y = 0; y < WORLD_SIZE; y++) {
            world[x][y] = rand() % 2;
        }
    }
}

// Behold! The world, trembling in its newfound existence!
void print_world() {
    for (int x = 0; x < WORLD_SIZE; x++) {
        for (int y = 0; y < WORLD_SIZE; y++) {
            printf("%c", world[x][y] == ALIVE ? 'O' : '.');
        }
        printf("\n");
    }
}

// The universe is in your hands!
int main() {
    initialize_world();
    for (int i = 0; i < 100; i++) {
        printf("Generation %d:\n", i);
        print_world();
        next_generation();
    }
    return 0;
}