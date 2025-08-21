//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Let's walk through a mysterious maze, shall we?
// Our trusted companion: a boolean maze representation.
int maze[10][10];

// A little introspection: what if we got lost?
int visited[10][10];

// Our compass: current coordinates and goal destination.
int cx, cy, gx, gy;

// A helping hand: a struct to guide our steps.
struct Move {
    int x, y;
    struct Move *next;
};

// Our trusty backpack: a linked list of possible moves.
struct Move *moves = NULL;

// Time to explore!
int explore(void) {
    // Let's not visit the same spot twice, shall we?
    visited[cx][cy] = 1;

    // Eureka! We found the exit!
    if (cx == gx && cy == gy) return 1;

    // Oh, look! A fork in the road.
    // Let's check all four possible directions.
    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, 1, 0, -1};
    for (int i = 0; i < 4; i++) {
        int nx = cx + dx[i];
        int ny = cy + dy[i];

        // Let's not fall off the edge now.
        if (nx < 0 || nx >= 10 || ny < 0 || ny >= 10) continue;

        // Is this path clear? Let's find out!
        if (maze[nx][ny] == 0 && visited[nx][ny] == 0) {
            // Let's remember this promising move.
            struct Move *newmove = malloc(sizeof(struct Move));
            newmove->x = nx;
            newmove->y = ny;
            newmove->next = moves;
            moves = newmove;
        }
    }

    // Did we hit a dead end?
    if (moves == NULL) return 0;

    // Let's follow the first promising move.
    cx = moves->x;
    cy = moves->y;
    struct Move *temp = moves;
    moves = moves->next;
    free(temp);

    // And let's recurse!
    return explore();
}

// Time to put our skills to the test!
int main(void) {
    // Let's set up our maze.
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = (rand() % 2) ? 1 : 0;
        }
    }

    // Let's choose a starting point and destination.
    cx = 0;
    cy = 0;
    gx = 9;
    gy = 9;

    // Let's see if we can find a way out.
    if (explore()) {
        printf("We found the exit!\n");
    } else {
        printf("We're trapped! SOS!\n");
    }

    return 0;
}