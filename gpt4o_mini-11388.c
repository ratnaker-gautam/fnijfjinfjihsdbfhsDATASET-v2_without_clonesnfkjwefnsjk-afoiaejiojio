//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10

typedef struct {
    int x, y;
} Point;

void printMaze(char maze[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(char maze[MAX][MAX], int x, int y) {
    return (x >= 0 && x < MAX && y >= 0 && y < MAX && (maze[x][y] == ' ' || maze[x][y] == 'E'));
}

bool findPath(char maze[MAX][MAX], Point start, Point end) {
    if (start.x == end.x && start.y == end.y) {
        return true;
    }

    if (isSafe(maze, start.x, start.y)) {
        maze[start.x][start.y] = '.'; // Mark the path
        
        // Move in all possible directions: up, down, left, right
        Point directions[] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };

        for (int i = 0; i < 4; i++) {
            Point next;
            next.x = start.x + directions[i].x;
            next.y = start.y + directions[i].y;
            if (findPath(maze, next, end)) {
                return true;
            }
        }
        
        maze[start.x][start.y] = ' '; // Backtrack
    }
    
    return false;
}

int main() {
    char maze[MAX][MAX] = {
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', ' ', '#', ' ', ' ', ' ', '#', 'E', '#'},
        {'#', ' ', '#', '#', ' ', '#', ' ', ' ', '#', '#'},
        {'#', ' ', ' ', ' ', ' ', '#', '#', ' ', '#', '#'},
        {'#', '#', '#', '#', ' ', '#', ' ', ' ', ' ', '#'},
        {'#', ' ', ' ', ' ', '#', '#', '#', ' ', '#', '#'},
        {'#', ' ', '#', ' ', ' ', ' ', '#', ' ', '#', '#'},
        {'#', ' ', '#', '#', ' ', '#', '#', ' ', '#', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    };

    Point start = {1, 1}; // Starting Point
    Point end = {1, 8}; // Ending Point

    printf("Original Maze:\n");
    printMaze(maze);
    
    if (findPath(maze, start, end)) {
        printf("Path found:\n");
        printMaze(maze);
    } else {
        printf("No path exists from Start to End!\n");
    }

    return 0;
}