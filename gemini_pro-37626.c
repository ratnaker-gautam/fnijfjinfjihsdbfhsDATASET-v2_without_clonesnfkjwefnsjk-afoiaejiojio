//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define GRID_SIZE 4
#define NUM_PAIRS 8

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    Coord pos;
    int value;
    int matched;
} Tile;

void shuffle(Tile *tiles, int num_tiles) {
    int i, j, k;
    Tile temp;

    for (i = 0; i < num_tiles; i++) {
        j = rand() % num_tiles;
        k = rand() % num_tiles;

        temp = tiles[i];
        tiles[i] = tiles[j];
        tiles[j] = temp;

        temp = tiles[k];
        tiles[k] = tiles[i];
        tiles[i] = temp;
    }
}

void print_grid(Tile *tiles, int grid_size) {
    int i, j;

    printf("  ");
    for (i = 0; i < grid_size; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < grid_size; i++) {
        printf("%d ", i);
        for (j = 0; j < grid_size; j++) {
            if (tiles[i * grid_size + j].matched) {
                printf("  ");
            } else {
                printf("%d ", tiles[i * grid_size + j].value);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Tile tiles[GRID_SIZE * GRID_SIZE];
    int i, j, k, l, m, n;

    // Initialize the tiles with random values
    for (i = 0; i < GRID_SIZE * GRID_SIZE; i++) {
        tiles[i].pos.x = i % GRID_SIZE;
        tiles[i].pos.y = i / GRID_SIZE;
        tiles[i].value = rand() % NUM_PAIRS;
        tiles[i].matched = 0;
    }

    // Find the matching pairs and mark them as matched
    for (i = 0; i < NUM_PAIRS; i++) {
        for (j = 0; j < GRID_SIZE * GRID_SIZE; j++) {
            if (tiles[j].value == i) {
                for (k = j + 1; k < GRID_SIZE * GRID_SIZE; k++) {
                    if (tiles[k].value == i) {
                        tiles[j].matched = 1;
                        tiles[k].matched = 1;
                        break;
                    }
                }
            }
        }
    }

    // Shuffle the tiles
    shuffle(tiles, GRID_SIZE * GRID_SIZE);

    // Print the initial grid
    print_grid(tiles, GRID_SIZE);

    // Get the player's first guess
    printf("Enter the coordinates of the first tile you want to flip (e.g. 1,2): ");
    scanf("%d,%d", &m, &n);

    // Flip the first tile
    tiles[m * GRID_SIZE + n].matched = 0;

    // Print the grid with the first tile flipped
    print_grid(tiles, GRID_SIZE);

    // Get the player's second guess
    printf("Enter the coordinates of the second tile you want to flip (e.g. 1,2): ");
    scanf("%d,%d", &l, &k);

    // Flip the second tile
    tiles[l * GRID_SIZE + k].matched = 0;

    // Print the grid with the second tile flipped
    print_grid(tiles, GRID_SIZE);

    // Check if the player matched the tiles
    if (tiles[m * GRID_SIZE + n].value == tiles[l * GRID_SIZE + k].value) {
        printf("Congratulations! You matched the tiles!\n");
    } else {
        printf("Sorry, you didn't match the tiles.\n");
    }

    return 0;
}