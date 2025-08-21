//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: automated
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

//Constants
#define MAZE_SIZE 10
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

//Directions
enum Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

//Maze structure
typedef struct {
    int maze[MAZE_SIZE][MAZE_SIZE];
    bool visited[MAZE_SIZE][MAZE_SIZE];
    int path[MAZE_SIZE * MAZE_SIZE];
    int pathLength;
} Maze;

//Initialize the maze
void initMaze(Maze *maze) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze->maze[i][j] = rand() % 2;
            maze->visited[i][j] = false;
        }
    }

    maze->maze[START_X][START_Y] = 0;
    maze->maze[END_X][END_Y] = 0;
}

//Print the maze
void printMaze(Maze *maze) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%d ", maze->maze[i][j]);
        }
        printf("\n");
    }
}

//Check if a given coordinate is valid
bool isValidCoordinate(Maze *maze, int x, int y) {
    return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && !maze->visited[x][y];
}

//Check if a given coordinate is the end point
bool isEndPoint(int x, int y) {
    return x == END_X && y == END_Y;
}

//Recursive function to find a path through the maze
bool findPath(Maze *maze, int x, int y) {
    //Check if the current coordinate is the end point
    if (isEndPoint(x, y)) {
        return true;
    }

    //Mark the current coordinate as visited
    maze->visited[x][y] = true;

    //Try all possible directions
    for (int i = 0; i < 4; i++) {
        int nextX = x;
        int nextY = y;

        switch (i) {
            case UP:
                nextX--;
                break;
            case RIGHT:
                nextY++;
                break;
            case DOWN:
                nextX++;
                break;
            case LEFT:
                nextY--;
                break;
        }

        //Check if the next coordinate is valid and if there is a path from that coordinate
        if (isValidCoordinate(maze, nextX, nextY) && findPath(maze, nextX, nextY)) {
            //Add the current coordinate to the path
            maze->path[maze->pathLength++] = x * MAZE_SIZE + y;

            return true;
        }
    }

    //If no path was found, mark the current coordinate as unvisited
    maze->visited[x][y] = false;

    return false;
}

int main() {
    //Create a new maze
    Maze maze;
    initMaze(&maze);

    //Print the maze
    printf("Maze:\n");
    printMaze(&maze);

    //Find a path through the maze
    if (findPath(&maze, START_X, START_Y)) {
        printf("\nPath:\n");
        for (int i = 0; i < maze.pathLength; i++) {
            printf("%d ", maze.path[i]);
        }
        printf("\n");
    } else {
        printf("\nNo path found.\n");
    }

    return 0;
}