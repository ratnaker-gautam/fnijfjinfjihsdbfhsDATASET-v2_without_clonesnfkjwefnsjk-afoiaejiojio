//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

int maze[MAZE_SIZE][MAZE_SIZE] = {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,1,1,1,0,1},
    {1,0,1,0,0,0,0,0,0,1},
    {1,0,1,0,1,1,1,1,0,1},
    {1,0,1,0,1,0,0,0,0,1},
    {1,0,1,0,1,0,1,1,0,1},
    {1,0,1,0,1,0,1,0,0,1},
    {1,0,1,0,0,0,1,0,1,1},
    {1,1,1,1,1,1,1,1,1,1}
};

Position start = {1,1};
Position end = {8,8};

int find_path(Position current, Position goal) {
    if(current.x == goal.x && current.y == goal.y) {
        return 1;
    }

    if(maze[current.x][current.y] == 1) {
        return 0;
    }

    if(find_path((Position){current.x+1, current.y}, goal)) {
        return 1;
    }

    if(find_path((Position){current.x, current.y+1}, goal)) {
        return 1;
    }

    if(find_path((Position){current.x-1, current.y}, goal)) {
        return 1;
    }

    if(find_path((Position){current.x, current.y-1}, goal)) {
        return 1;
    }

    return 0;
}

int main() {
    if(find_path(start, end)) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}