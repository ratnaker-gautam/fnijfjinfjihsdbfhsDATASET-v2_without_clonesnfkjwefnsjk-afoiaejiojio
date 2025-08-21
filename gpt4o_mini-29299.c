//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 10
#define WALL 'X'
#define PATH ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
} Position;

char castle[SIZE][SIZE] = {
    {'S', ' ', ' ', 'X', ' ', ' ', ' ', 'X', ' ', ' '},
    {'X', 'X', ' ', 'X', ' ', 'X', ' ', 'X', 'E', 'X'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X', ' '},
    {'X', 'X', 'X', 'X', 'X', 'X', 'X', ' ', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', 'X', 'X', 'X', 'X', 'X', ' ', 'X', 'X', 'X'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X', ' '},
    {'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', ' '}
};

bool isSafe(int x, int y, bool visited[SIZE][SIZE]) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && 
            (castle[x][y] == PATH || castle[x][y] == END) && !visited[x][y]);
}

void printCastle() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", castle[i][j]);
        }
        printf("\n");
    }
}

bool findPath(Position pos, bool visited[SIZE][SIZE]) {
    if (castle[pos.x][pos.y] == END) {
        return true;
    }

    if (isSafe(pos.x, pos.y, visited)) {
        visited[pos.x][pos.y] = true;

        // Move Up
        Position nextPos = {pos.x - 1, pos.y};
        if (findPath(nextPos, visited)) {
            return true;
        }

        // Move Down
        nextPos = (Position) {pos.x + 1, pos.y};
        if (findPath(nextPos, visited)) {
            return true;
        }

        // Move Left
        nextPos = (Position) {pos.x, pos.y - 1};
        if (findPath(nextPos, visited)) {
            return true;
        }

        // Move Right
        nextPos = (Position) {pos.x, pos.y + 1};
        if (findPath(nextPos, visited)) {
            return true;
        }

        visited[pos.x][pos.y] = false; // Backtrack
    }
    return false;
}

int main() {
    printf("Welcome to the Castle of Pathfinding!\n\n");
    printf("Current layout of the castle:\n");
    printCastle();

    Position start = {0, 0};
    Position end = {1, 8};
    bool visited[SIZE][SIZE] = {false};

    if (findPath(start, visited)) {
        printf("\nA path has been discovered to the treasure! Huzzah!\n");
    } else {
        printf("\nAlas! No path could be found to the treasure.\n");
    }

    return 0;
}