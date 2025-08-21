//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_WIDTH 8
#define MAZE_HEIGHT 8
#define MAZE_START_X 0
#define MAZE_START_Y 0
#define MAZE_END_X 7
#define MAZE_END_Y 7

// Define the maze as a 2D array of characters
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#'}
};

// Define the directions that we can move in
int dx[] = {0, 1, 0, -1};
int dy[] = {-1, 0, 1, 0};

// Define the queue of positions to visit
typedef struct {
    int x;
    int y;
} Position;

Position queue[MAZE_WIDTH * MAZE_HEIGHT];
int head = 0;
int tail = 0;

// Enqueue a position
void enqueue(int x, int y) {
    queue[tail].x = x;
    queue[tail].y = y;
    tail = (tail + 1) % (MAZE_WIDTH * MAZE_HEIGHT);
}

//Dequeue a position
Position dequeue() {
    Position position = queue[head];
    head = (head + 1) % (MAZE_WIDTH * MAZE_HEIGHT);
    return position;
}

// Check if a position is valid
int is_valid(int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] != '#';
}

//Find the shortest path through the maze using BFS
int find_path() {
    //Enqueue the starting position
    enqueue(MAZE_START_X, MAZE_START_Y);

    //Set the distances of all positions to -1
    int distances[MAZE_WIDTH][MAZE_HEIGHT];
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            distances[i][j] = -1;
        }
    }

    //Set the distance of the starting position to 0
    distances[MAZE_START_Y][MAZE_START_X] = 0;

    //While the queue is not empty
    while (head != tail) {
        //Dequeue the first position from the queue
        Position position = dequeue();

        //If the position is the end position, return the distance
        if (position.x == MAZE_END_X && position.y == MAZE_END_Y) {
            return distances[position.y][position.x];
        }

        //For each direction
        for (int i = 0; i < 4; i++) {
            //Calculate the new position
            int new_x = position.x + dx[i];
            int new_y = position.y + dy[i];

            //If the new position is valid and has not been visited
            if (is_valid(new_x, new_y) && distances[new_y][new_x] == -1) {
                //Enqueue the new position
                enqueue(new_x, new_y);

                //Set the distance of the new position to the distance of the current position plus 1
                distances[new_y][new_x] = distances[position.y][position.x] + 1;
            }
        }
    }

    // No path found.
    return -1;
}

// Print the maze
void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    //Find the shortest path through the maze
    int distance = find_path();

    //If a path was found, print it
    if (distance != -1) {
        printf("The shortest path through the maze is %d steps long.\n", distance);
    } else {
        printf("No path found.\n");
    }

    //Print the maze
    print_maze();

    return 0;
}