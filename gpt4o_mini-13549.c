//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 5

typedef struct {
    int x;
    int y;
} Position;

char map[SIZE][SIZE] = {
    {'S', '.', '.', '.', 'E'},
    {'.', '#', '#', '.', '.'},
    {'.', '.', '.', '#', '.'},
    {'.', '#', '.', '.', '.'},
    {'.', '.', '.', '.', '.'}
};

bool is_valid_move(Position pos) {
    if (pos.x < 0 || pos.x >= SIZE || pos.y < 0 || pos.y >= SIZE) {
        return false;
    }
    return map[pos.x][pos.y] != '#';
}

void print_map(Position pos) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == pos.x && j == pos.y) {
                printf("X "); // Mark current position
            } else {
                printf("%c ", map[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool navigate(Position current, Position destination) {
    if (current.x == destination.x && current.y == destination.y) {
        return true;
    }

    if (!is_valid_move(current)) {
        return false;
    }

    // Recursive exploration in four possible directions
    Position next;

    // Move right
    next.x = current.x;
    next.y = current.y + 1;
    if (navigate(next, destination)) {
        printf("Moving Right: (%d, %d)\n", next.x, next.y);
        return true;
    }

    // Move down
    next.x = current.x + 1;
    next.y = current.y;
    if (navigate(next, destination)) {
        printf("Moving Down: (%d, %d)\n", next.x, next.y);
        return true;
    }

    // Move left
    next.x = current.x;
    next.y = current.y - 1;
    if (navigate(next, destination)) {
        printf("Moving Left: (%d, %d)\n", next.x, next.y);
        return true;
    }

    // Move up
    next.x = current.x - 1;
    next.y = current.y;
    if (navigate(next, destination)) {
        printf("Moving Up: (%d, %d)\n", next.x, next.y);
        return true;
    }

    return false; // Dead end
}

int main() {
    Position start = {0, 0}; // Start position 'S'
    Position end = {0, 4}; // End position 'E'

    printf("Starting Navigation Simulation...\n");
    print_map(start);

    if (navigate(start, end)) {
        printf("Successfully reached the destination!\n");
    } else {
        printf("No valid path to the destination.\n");
    }

    return 0;
}