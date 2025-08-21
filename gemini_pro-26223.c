//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 10

typedef struct {
    int x, y;
    int w, h;
} Rect;

// Generate a random rectangle
Rect randomRect() {
    Rect r;
    r.x = rand() % (WIDTH - 4) + 2;
    r.y = rand() % (HEIGHT - 4) + 2;
    r.w = rand() % (WIDTH - r.x - 2) + 2;
    r.h = rand() % (HEIGHT - r.y - 2) + 2;
    return r;
}

// Check if two rectangles intersect
int intersect(Rect r1, Rect r2) {
    return (r1.x < r2.x + r2.w && r1.x + r1.w > r2.x &&
            r1.y < r2.y + r2.h && r1.y + r1.h > r2.y);
}

// Generate a dungeon with procedural generation
void generateDungeon(char grid[HEIGHT][WIDTH]) {
    // Initialize the grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '#';
        }
    }

    // Generate rooms
    Rect rooms[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i] = randomRect();
        for (int j = 0; j < i; j++) {
            if (intersect(rooms[i], rooms[j])) {
                i--;
                break;
            }
        }
    }

    // Create the rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int x = rooms[i].x; x < rooms[i].x + rooms[i].w; x++) {
            for (int y = rooms[i].y; y < rooms[i].y + rooms[i].h; y++) {
                grid[y][x] = '.';
            }
        }
    }

    // Create the corridors
    for (int i = 0; i < MAX_ROOMS - 1; i++) {
        // Get the center of the two rooms
        int x1 = rooms[i].x + rooms[i].w / 2;
        int y1 = rooms[i].y + rooms[i].h / 2;
        int x2 = rooms[i + 1].x + rooms[i + 1].w / 2;
        int y2 = rooms[i + 1].y + rooms[i + 1].h / 2;

        // Create the corridor
        for (int x = x1; x < x2; x++) {
            grid[y1][x] = '.';
        }
        for (int y = y1; y < y2; y++) {
            grid[y][x2] = '.';
        }
    }
}

// Print the grid
void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a grid
    char grid[HEIGHT][WIDTH];

    // Generate a dungeon
    generateDungeon(grid);

    // Print the grid
    printGrid(grid);

    return 0;
}