//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

//Struct to represent a cell in the maze
typedef struct {
    int x;
    int y;
} Cell;

//Function to initialize the maze with walls
void initializeMaze(int maze[10][10]) {
    for(int i=0; i<10; i++) {
        for(int j=0; j<10; j++) {
            maze[i][j] = 1;
        }
    }
}

//Function to print the maze
void printMaze(int maze[10][10]) {
    for(int i=0; i<10; i++) {
        for(int j=0; j<10; j++) {
            if(maze[i][j] == 1) {
                printf("X ");
            }
            else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

//Function to find the path through the maze
void findPath(int maze[10][10], Cell start, Cell end) {
    int path[100];
    int pathIndex = 0;
    Cell current = start;
    while(current.x!= end.x || current.y!= end.y) {
        if(current.x > 0 && maze[current.x-1][current.y] == 0) {
            path[pathIndex++] = current.x-1;
            current.x--;
        }
        else if(current.x < 9 && maze[current.x+1][current.y] == 0) {
            path[pathIndex++] = current.x+1;
            current.x++;
        }
        else if(current.y > 0 && maze[current.x][current.y-1] == 0) {
            path[pathIndex++] = current.y-1;
            current.y--;
        }
        else if(current.y < 9 && maze[current.x][current.y+1] == 0) {
            path[pathIndex++] = current.y+1;
            current.y++;
        }
        else {
            printf("No path found\n");
            return;
        }
    }
    printf("Path found: ");
    for(int i=0; i<pathIndex; i++) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

//Main function
int main() {
    int maze[10][10];
    initializeMaze(maze);
    printMaze(maze);
    Cell start = {0, 0};
    Cell end = {9, 9};
    findPath(maze, start, end);
    return 0;
}