//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // The mighty walls
            } else {
                maze[y][x] = ' '; // Open space for brave adventurers
            }
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n'); // Yes, we like newline characters around here.
    }
}

void createPath(Position pos) {
    // Let's make it fun and go wild! 
    // Randomly destroy walls and create paths (or, as we like to call them, chaos routes!)
    
    const int directions[4][2] = { {0, 2}, {2, 0}, {0, -2}, {-2, 0} };
    for (int i = 0; i < 4; i++) {
        int nextDir = rand() % 4;

        // We tried to do some fancy math here, but we just ended up with head-spinning numbers!
        Position next = { pos.x + directions[nextDir][0], pos.y + directions[nextDir][1] };

        // Check bounds, because even walls can get carried away!
        if (next.x > 0 && next.x < WIDTH && next.y > 0 && next.y < HEIGHT) {
            if (maze[next.y][next.x] == ' ') {
                // Uh-oh! Someone already dug there. Let's keep it secret.
                continue;
            }
            maze[pos.y + (next.y - pos.y) / 2][pos.x + (next.x - pos.x) / 2] = ' '; // Knock down a wall!
            maze[next.y][next.x] = ' '; // Leave a message behind... er, a path!
            createPath(next); // Go deeper into the chaos!
        }
    }
}

void generateMaze() {
    srand(time(NULL)); // Oh yes, randomness is in the air!

    Position start = { 1, 1 }; // Our hero starts here!
    maze[start.y][start.x] = ' '; // Clear the path for our valiant hero
    createPath(start);
}

int main() {
    printf("Welcome to the Maze of Absurdity!\n");
    printf("This maze may or may not lead you to treasure, but we promise laughs!\n\n");

    initializeMaze();
    generateMaze();
    
    printf("Here is your chaotic wonderland of a maze:\n");
    printMaze();

    printf("\nCongratulations! You’ve survived the maze (for now)! \n");
    printf("Remember, if you hear goblins laughing in the distance, just pretend you’re lost!\n");

    return 0;
}