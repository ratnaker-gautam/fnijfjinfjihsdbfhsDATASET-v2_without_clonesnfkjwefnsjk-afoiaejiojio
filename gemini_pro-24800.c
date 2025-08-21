//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: immersive
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Types
typedef struct {
    int x, y;
} Point;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

// Prototypes
void initWorld(char world[][WIDTH]);
void drawWorld(char world[][WIDTH]);
void movePlayer(char world[][WIDTH], Point *player, Direction direction);
bool checkCollision(char world[][WIDTH], Point *player);
int main();

// Main function
int main() {
    srand(time(NULL)); // Seed random number generator

    // Initialize the world
    char world[HEIGHT][WIDTH];
    initWorld(world);

    // Initialize the player
    Point player = {WIDTH / 2, HEIGHT / 2};

    // Game loop
    while (true) {
        // Draw the world
        drawWorld(world);

        // Prompt the player for input
        puts("Enter a direction (w/s/a/d): ");
        char input = getchar(); getchar(); // Read input and discard newline

        // Convert input to a direction
        Direction direction;
        switch (input) {
            case 'w':
                direction = UP;
                break;
            case 's':
                direction = DOWN;
                break;
            case 'a':
                direction = LEFT;
                break;
            case 'd':
                direction = RIGHT;
                break;
        }

        // Move the player
        movePlayer(world, &player, direction);

        // Check for collision
        if (checkCollision(world, &player)) {
            puts("Game over!");
            break;
        }
    }

    return 0;
}

// Initialize the world
void initWorld(char world[][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                world[y][x] = '#'; // Walls
            } else {
                world[y][x] = ' '; // Open space
            }
        }
    }

    // Generate obstacles
    for (int i = 0; i < 10; i++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        world[y][x] = '#';
    }
}

// Draw the world
void drawWorld(char world[][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(world[y][x]);
        }
        putchar('\n');
    }
}

// Move the player
void movePlayer(char world[][WIDTH], Point *player, Direction direction) {
    int nextX = player->x, nextY = player->y;
    switch (direction) {
        case UP:
            nextY--;
            break;
        case DOWN:
            nextY++;
            break;
        case LEFT:
            nextX--;
            break;
        case RIGHT:
            nextX++;
            break;
    }

    // Check if the move is valid
    if (world[nextY][nextX] != '#') {
        // Move the player
        player->x = nextX;
        player->y = nextY;
    }
}

// Check for collision
bool checkCollision(char world[][WIDTH], Point *player) {
    return world[player->y][player->x] == '#';
}