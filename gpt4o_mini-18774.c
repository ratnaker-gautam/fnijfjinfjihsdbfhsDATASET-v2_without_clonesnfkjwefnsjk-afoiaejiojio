//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

#define MAZE_SIZE 5
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'

char maze[MAZE_SIZE][MAZE_SIZE] = {
    { 'S', '#', '#', '#', '#' },
    { ' ', ' ', ' ', '#', ' ' },
    { '#', '#', ' ', '#', ' ' },
    { '#', ' ', ' ', ' ', ' ' },
    { '#', '#', '#', 'E', '#' }
};

typedef struct {
    int x, y; // Coordinates in the maze
} Point;

typedef struct {
    Point start;  // Start point for this process
    Point end;    // End point (E)
} ProcessData;

void printMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int isMoving() {
    return (rand() % 2); // Simulates random movement either up or down 
}

void *findRoute(Point start, Point end) {
    if (start.x < 0 || start.x >= MAZE_SIZE || start.y < 0 || start.y >= MAZE_SIZE) {
        return NULL;
    }
    if (maze[start.x][start.y] == WALL) {
        return NULL;
    }
    if (start.x == end.x && start.y == end.y) {
        return (void *)1; // Found the end
    }

    maze[start.x][start.y] = WALL; // Mark as visited

    // Traverse in all directions (left, right, up, down)
    Point directions[] = {
        {start.x, start.y - 1}, // Left
        {start.x, start.y + 1}, // Right
        {start.x - 1, start.y}, // Up
        {start.x + 1, start.y}  // Down
    };

    for (int i = 0; i < 4; i++) {
        if (findRoute(directions[i], end) != NULL) {
            return (void *)1; // Found a way
        }
    }

    maze[start.x][start.y] = PATH; // Unmark the visited cell
    return NULL;
}

int main() {
    pid_t pids[4];
    ProcessData processData[4];
    int numProcesses = 0;

    Point endPoint = {4, 3}; // Endpoint coordinates

    printf("Maze before search:\n");
    printMaze();

    for (int i = 0; i < 4; i++) {
        processData[i].start.x = (i < 2) ? 0 : 1; // Varying starting heights
        processData[i].start.y = i % 2;           // Varying starting columns
        processData[i].end = endPoint;

        if ((pids[i] = fork()) == 0) {
            // Child process
            int result = (int)(findRoute(processData[i].start, processData[i].end) != NULL);
            exit(result); // Exit with result indicating success (1) or failure (0)
        } else {
            numProcesses++;
        }
    }

    for (int i = 0; i < numProcesses; i++) {
        int status;
        waitpid(pids[i], &status, 0);
        if (WIFEXITED(status) && WEXITSTATUS(status) == 1) {
            printf("Process %d found the exit!\n", pids[i]);
        } else {
            printf("Process %d could not find the exit.\n", pids[i]);
        }
    }

    printf("Maze after search:\n");
    printMaze();

    return 0;
}