//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 20

char maze[MAX][MAX] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', '#', ' ', ' ', '#'},
    {'#', '#', '#', ' ', '#', ' ', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', ' ', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

bool visited[MAX][MAX] = {false};
int path[MAX][MAX];
int start_x = 1, start_y = 1;
int dest_x = 8, dest_y = 8;
int path_length = 0;

void printMaze() {
    printf("The maze of love:\n");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (maze[i][j] == ' ') {
                printf("  ");
            } else if (maze[i][j] == '#') {
                printf("##");
            }
        }
        printf("\n");
    }
}

bool isValidMove(int x, int y) {
    return (x >= 0 && x < MAX && y >= 0 && y < MAX && maze[x][y] == ' ' && !visited[x][y]);
}

bool findPath(int x, int y) {
    if (x == dest_x && y == dest_y) {
        path[path_length][0] = x;
        path[path_length][1] = y;
        path_length++;
        return true; // Found the path to the heart
    }

    if (isValidMove(x, y)) {
        visited[x][y] = true;
        path[path_length][0] = x;
        path[path_length][1] = y;
        path_length++;

        // Move in all four possible directions
        if (findPath(x + 1, y) || findPath(x, y + 1) || findPath(x - 1, y) || findPath(x, y - 1)) {
            return true;
        }

        // Backtrack: unmark the current cell and remove it from the path
        visited[x][y] = false;
        path_length--;
    }
    return false; // No valid move found
}

void printPath() {
    printf("The path to the heart:\n");
    for (int i = 0; i < path_length; i++) {
        printf("(%d, %d) -> ", path[i][0], path[i][1]);
    }
    printf("(%d, %d)\n", dest_x, dest_y);
}

int main() {
    printf("Welcome, brave heart, to your journey of love.\n");
    printMaze();

    if (findPath(start_x, start_y)) {
        printPath();
        printf("You have successfully navigated the maze of love!\n");
    } else {
        printf("Alas, the path to the heart is blocked...\n");
    }

    return 0;
}