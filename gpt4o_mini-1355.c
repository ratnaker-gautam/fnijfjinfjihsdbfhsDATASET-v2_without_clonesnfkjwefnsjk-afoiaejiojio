//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EMPTY 0
#define BLOCKED 1
#define OPEN 2

typedef struct {
    int **grid;
    int width;
    int height;
} Percolation;

Percolation* createPercolation(int width, int height);
void destroyPercolation(Percolation* perc);
void randomizeGrid(Percolation* perc, double openProb);
void displayGrid(Percolation* perc, int showBlocked);
int percolates(Percolation* perc);
int dfs(Percolation* perc, int x, int y, int visited[][perc->width]);

int main() {
    srand(time(NULL));
    
    int width, height;
    double openProb;

    printf("Enter the width of the grid: ");
    scanf("%d", &width);
    printf("Enter the height of the grid: ");
    scanf("%d", &height);
    printf("Enter the probability of cell being open (between 0 and 1): ");
    scanf("%lf", &openProb);

    Percolation* perc = createPercolation(width, height);
    randomizeGrid(perc, openProb);

    printf("Initial Grid:\n");
    displayGrid(perc, 1);

    if (percolates(perc)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    destroyPercolation(perc);
    return 0;
}

Percolation* createPercolation(int width, int height) {
    Percolation* perc = malloc(sizeof(Percolation));
    perc->width = width;
    perc->height = height;
    perc->grid = malloc(height * sizeof(int*));
    for (int i = 0; i < height; i++) {
        perc->grid[i] = malloc(width * sizeof(int));
    }
    return perc;
}

void destroyPercolation(Percolation* perc) {
    for (int i = 0; i < perc->height; i++) {
        free(perc->grid[i]);
    }
    free(perc->grid);
    free(perc);
}

void randomizeGrid(Percolation* perc, double openProb) {
    for (int i = 0; i < perc->height; i++) {
        for (int j = 0; j < perc->width; j++) {
            perc->grid[i][j] = (rand() / (RAND_MAX + 1.0)) < openProb ? OPEN : BLOCKED;
        }
    }
}

void displayGrid(Percolation* perc, int showBlocked) {
    for (int i = 0; i < perc->height; i++) {
        for (int j = 0; j < perc->width; j++) {
            if (perc->grid[i][j] == OPEN) {
                printf(". ");
            } else if (showBlocked && perc->grid[i][j] == BLOCKED) {
                printf("# ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int percolates(Percolation* perc) {
    int visited[perc->height][perc->width];
    for (int i = 0; i < perc->height; i++) {
        for (int j = 0; j < perc->width; j++) {
            visited[i][j] = 0;
        }
    }

    for (int j = 0; j < perc->width; j++) {
        if (perc->grid[0][j] == OPEN && !visited[0][j]) {
            if (dfs(perc, 0, j, visited)) {
                return 1; // Percolates
            }
        }
    }
    return 0; // Does not percolate
}

int dfs(Percolation* perc, int x, int y, int visited[][perc->width]) {
    if (x == perc->height - 1) {
        return 1; // Reached the bottom row
    }
    visited[x][y] = 1;

    int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        
        if (newX >= 0 && newX < perc->height && newY >= 0 && newY < perc->width &&
            perc->grid[newX][newY] == OPEN && !visited[newX][newY]) {
            if (dfs(perc, newX, newY, visited)) {
                return 1; // Successful path
            }
        }
    }
    return 0; // No path found
}