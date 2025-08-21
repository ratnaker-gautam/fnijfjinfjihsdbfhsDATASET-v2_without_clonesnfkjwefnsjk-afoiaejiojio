//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 40

struct room {
    int x, y;
    int visited;
    int exits[4]; // N, E, S, W
};

struct maze {
    struct room rooms[WIDTH * HEIGHT];
    int width, height;
};

void create_maze(struct maze *maze) {
    int i, j;

    // Initialize all rooms
    for (i = 0; i < maze->width; i++) {
        for (j = 0; j < maze->height; j++) {
            maze->rooms[i * maze->height + j].x = i;
            maze->rooms[i * maze->height + j].y = j;
            maze->rooms[i * maze->height + j].visited = 0;
            maze->rooms[i * maze->height + j].exits[0] = 0;
            maze->rooms[i * maze->height + j].exits[1] = 0;
            maze->rooms[i * maze->height + j].exits[2] = 0;
            maze->rooms[i * maze->height + j].exits[3] = 0;
        }
    }

    // Create the maze by randomly choosing a starting room and then carving out paths
    int x, y;
    int dx, dy;
    int visited;

    srand(time(NULL));

    x = rand() % maze->width;
    y = rand() % maze->height;

    while (visited < maze->width * maze->height) {
        visited = 0;

        // Check if the current room has any unvisited exits
        for (i = 0; i < 4; i++) {
            if (maze->rooms[x * maze->height + y].exits[i] == 0) {
                visited++;
            }
        }

        // If there are no unvisited exits, move back to the previous room
        if (visited == 0) {
            x = maze->rooms[x * maze->height + y].x;
            y = maze->rooms[x * maze->height + y].y;
            continue;
        }

        // Choose a random unvisited exit
        i = rand() % 4;
        while (maze->rooms[x * maze->height + y].exits[i] != 0) {
            i = (i + 1) % 4;
        }

        // Carve out the path
        switch (i) {
            case 0: // North
                dx = 0;
                dy = -1;
                break;
            case 1: // East
                dx = 1;
                dy = 0;
                break;
            case 2: // South
                dx = 0;
                dy = 1;
                break;
            case 3: // West
                dx = -1;
                dy = 0;
                break;
        }

        maze->rooms[x * maze->height + y].exits[i] = 1;
        maze->rooms[(x + dx) * maze->height + (y + dy)].exits[(i + 2) % 4] = 1;

        // Move to the next room
        x += dx;
        y += dy;
    }
}

void print_maze(struct maze *maze) {
    int i, j;

    // Print the top border
    for (i = 0; i < maze->width * 2 + 1; i++) {
        printf("#");
    }
    printf("\n");

    // Print the maze
    for (i = 0; i < maze->height; i++) {
        // Print the left border
        printf("#");

        // Print the room
        for (j = 0; j < maze->width; j++) {
            if (maze->rooms[i * maze->height + j].exits[0] == 0) {
                printf("#"); // North wall
            } else {
                printf(" ");
            }

            if (maze->rooms[i * maze->height + j].exits[1] == 0) {
                printf("#"); // East wall
            } else {
                printf(" ");
            }

            if (maze->rooms[i * maze->height + j].exits[2] == 0) {
                printf("#"); // South wall
            } else {
                printf(" ");
            }

            if (maze->rooms[i * maze->height + j].exits[3] == 0) {
                printf("#"); // West wall
            } else {
                printf(" ");
            }
        }

        // Print the right border
        printf("#\n");
    }

    // Print the bottom border
    for (i = 0; i < maze->width * 2 + 1; i++) {
        printf("#");
    }
    printf("\n");
}

int main(void) {
    struct maze maze;

    maze.width = WIDTH;
    maze.height = HEIGHT;

    create_maze(&maze);
    print_maze(&maze);

    return 0;
}