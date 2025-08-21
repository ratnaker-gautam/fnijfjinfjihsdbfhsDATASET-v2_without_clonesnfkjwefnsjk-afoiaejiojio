//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int grid[HEIGHT][WIDTH];
    bool visited[HEIGHT][WIDTH];
    int openSites;
} Percolation;

void initializePercolation(Percolation *p) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            p->grid[i][j] = 0; // closed site
            p->visited[i][j] = false; // unvisited
        }
    }
    p->openSites = 0;
}

void displayGrid(Percolation *p) {
    printf("Percolation grid:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (p->grid[i][j] == 1) {
                printf("█ ");
            } else {
                printf("░ ");
            }
        }
        printf("\n");
    }
}

bool isValid(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

void dfs(Percolation *p, int x, int y) {
    if (!isValid(x, y) || p->visited[x][y] || p->grid[x][y] == 0) {
        return;
    }
    p->visited[x][y] = true;

    // Check if we reached the bottom row
    if (x == HEIGHT - 1) {
        printf("Water percolated to the bottom row!\n");
    }

    // Explore neighbors (up, down, left, right)
    dfs(p, x - 1, y); // up
    dfs(p, x + 1, y); // down
    dfs(p, x, y - 1); // left
    dfs(p, x, y + 1); // right
}

void openSite(Percolation *p, int x, int y) {
    if (isValid(x, y) && p->grid[x][y] == 0) {
        p->grid[x][y] = 1; // open site
        p->openSites++;
        printf("Opened site at (%d, %d)\n", x, y);
        // Check if water can flow from this site
        if (x == 0) {
            dfs(p, x, y);
        }
    }
}

void randomOpenSites(Percolation *p, int numSites) {
    srand(time(NULL));
    for (int i = 0; i < numSites; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        openSite(p, x, y);
    }
}

int main() {
    Percolation p;
    initializePercolation(&p);

    int numSitesToOpen = 20;
    randomOpenSites(&p, numSitesToOpen);

    displayGrid(&p);

    // Check for percolation from the top to the bottom
    for (int j = 0; j < WIDTH; j++) {
        if (p.grid[0][j] == 1) {
            dfs(&p, 0, j);
        }
    }

    // Reset visited for possible future checks
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            p.visited[i][j] = false; // Reset visited status
        }
    }

    // Output how many sites were opened
    printf("Total open sites: %d\n", p.openSites);

    return 0;
}