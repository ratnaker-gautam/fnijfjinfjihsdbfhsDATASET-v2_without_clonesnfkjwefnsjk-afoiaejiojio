//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int width = 50;
    int height = 50;
    int grid[height][width];
    
    srand(time(NULL));
    
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    
    printf("Initial Grid:\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    
    printf("\n");
    
    for (int generation = 0; generation < 10; generation++) {
        printf("Generation %d:\n", generation + 1);
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                int neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (i + k >= 0 && i + k < height &&
                            j + l >= 0 && j + l < width) {
                            neighbors += grid[i + k][j + l];
                        }
                    }
                }
                
                if (grid[i][j] == 1 && (neighbors == 2 || neighbors == 3)) {
                    grid[i][j] = 1;
                } else if (grid[i][j] == 1 && neighbors < 2) {
                    grid[i][j] = 0;
                } else if (grid[i][j] == 0 && neighbors == 3) {
                    grid[i][j] = 1;
                }
            }
        }
        
        printf("Initial Grid:\n");
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
        
        printf("\n");
    }
    
    return 0;
}