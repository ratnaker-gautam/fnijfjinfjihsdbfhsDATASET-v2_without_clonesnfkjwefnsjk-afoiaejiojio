//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SHAPES 10
#define GRID_SIZE 5

// Function to display the grid
void display_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to shift the shape position
void shift_shape(char grid[GRID_SIZE][GRID_SIZE], int x1, int y1, int x2, int y2) {
    if (x2 >= 0 && x2 < GRID_SIZE && y2 >= 0 && y2 < GRID_SIZE) {
        grid[x2][y2] = grid[x1][y1];
        grid[x1][y1] = '.';
    }
}

// Function to search for a shape in the grid
void search_shape(char grid[GRID_SIZE][GRID_SIZE], char shape) {
    int found = 0;
    printf("Searching for shape: %c\n", shape);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == shape) {
                found++;
                printf("Shape found at (%d, %d)\n", i, j);
                // Transform the shape to a new position (shape-shifting)
                int new_x = (i + 1) % GRID_SIZE;
                int new_y = (j + 1) % GRID_SIZE;
                shift_shape(grid, i, j, new_x, new_y);
                printf("Shape shifted to (%d, %d)\n\n", new_x, new_y);
                display_grid(grid);
            }
        }
    }
    if (found == 0) {
        printf("Shape %c not found in the grid!\n", shape);
    }
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE] = {
        {'A', '.', '.', 'B', '.'},
        {'.', '.', 'C', '.', 'C'},
        {'.', 'D', '.', '.', '.'},
        {'.', '.', 'B', '.', '.'},
        {'E', '.', '.', '.', '.'}
    };

    char shapes[MAX_SHAPES] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J'};
    int choice;

    printf("Welcome to the Shape Shifting Search Program!\n\n");
    display_grid(grid);

    while (1) {
        printf("Choose a shape to search (0 to %d) or (-1 to exit): ", MAX_SHAPES - 1);
        
        for (int i = 0; i < MAX_SHAPES; i++) {
            if (shapes[i] != 0) {
                printf(" %c ", shapes[i]);
            }
        }
        printf("\n");

        scanf("%d", &choice);
        
        if (choice == -1) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        if (choice < 0 || choice >= MAX_SHAPES || shapes[choice] == 0) {
            printf("Invalid choice! Please pick again.\n");
            continue;
        }

        search_shape(grid, shapes[choice]);
        shapes[choice] = 0; // Remove shape after search
    }

    return 0;
}