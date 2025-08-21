//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int x;
    int y;
} Point;

char grid[SIZE][SIZE];
int visited[SIZE][SIZE];

void initializeGrid() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            grid[i][j] = '.';
}

void printGrid() {
    printf("\n*** Love's Garden ***\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void resetVisited() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            visited[i][j] = 0;
}

int isWithinBounds(Point p) {
    return p.x >= 0 && p.x < SIZE && p.y >= 0 && p.y < SIZE;
}

int flow(Point p) {
    if (p.x == SIZE - 1 && grid[p.x][p.y] == 'W') {
        return 1;
    }
    
    if (!isWithinBounds(p) || visited[p.x][p.y] || grid[p.x][p.y] != 'W')
        return 0;

    visited[p.x][p.y] = 1;

    Point directions[] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}}; // Left, Right, Up, Down

    for (int i = 0; i < 4; i++) {
        Point newPoint = {p.x + directions[i].x, p.y + directions[i].y};
        if (flow(newPoint)) {
            return 1;
        }
    }
    return 0;
}

void pourWater(int x, int y) {
    if (grid[x][y] == '.') {
        grid[x][y] = 'W';
        printf("As love pours in at (%d, %d), it begins to flow...\n", x, y);
        resetVisited();
        if (flow((Point){0, y})) {
            printf("Love flows through to the depths!\n");
        } else {
            printf("Alas, love gets stuck. Where shall it go?\n");
        }
    } else {
        printf("This spot is already filled with love!\n");
    }
}

void romanticSimulation() {
    srand(time(NULL));
    int randX = rand() % SIZE;
    int randY = rand() % SIZE;
    pourWater(randX, randY);
}

int main() {
    initializeGrid();

    printf("Welcome to the Percolation of Love Simulator!\n\n");

    while (1) {
        printGrid();
        printf("Pour love (W) into the garden (enter x and y; -1 to quit): ");
        int x, y;
        scanf("%d %d", &x, &y);

        if (x == -1 || y == -1) {
            printf("Exiting... The love garden will always bloom in memories.\n");
            break;
        }

        if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
            printf("Coordinates out of bounds! Let your love be within the garden.\n");
        } else {
            pourWater(x, y);
        }

        romanticSimulation();
    }

    return 0;
}