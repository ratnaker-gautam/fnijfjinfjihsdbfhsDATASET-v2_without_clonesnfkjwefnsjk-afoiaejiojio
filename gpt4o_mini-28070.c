//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: recursive
#include <stdio.h>
#include <stdbool.h>

#define SIZE 5

void print_map(char map[SIZE][SIZE], int x, int y) {
    // Print the map and highlight the current position
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == x && j == y) {
                printf("[*] "); // Current position
            } else {
                printf("[%c] ", map[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool valid_move(char map[SIZE][SIZE], int x, int y) {
    // Check if the move is within bounds and not an obstacle (represented by 'X')
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && map[x][y] != 'X');
}

bool navigate(char map[SIZE][SIZE], int x, int y, int dest_x, int dest_y) {
    // If the current position is the destination
    if (x == dest_x && y == dest_y) {
        printf("Reached destination at (%d, %d)!\n", x, y);
        return true;
    }
    
    // Print the current state of the map
    print_map(map, x, y);
    
    // Possible moves: Down, Up, Right, Left
    int moves[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    
    // Try each move recursively
    for (int i = 0; i < 4; i++) {
        int new_x = x + moves[i][0];
        int new_y = y + moves[i][1];

        if (valid_move(map, new_x, new_y)) {
            // Make the move
            map[new_x][new_y] = '*'; // Mark as visited
            
            // Recur for next position
            if (navigate(map, new_x, new_y, dest_x, dest_y)) {
                return true; // If destination is reached
            }

            // Backtrack: unmark the position
            map[new_x][new_y] = ' ';
        }
    }
    
    return false; // No path found
}

int main() {
    char map[SIZE][SIZE] = {
        {' ', ' ', 'X', ' ', ' '},
        {' ', 'X', 'X', 'X', ' '},
        {' ', ' ', ' ', 'X', ' '},
        {' ', 'X', ' ', ' ', ' '},
        {' ', ' ', 'X', ' ', ' '}
    };

    int start_x = 0, start_y = 0;
    int dest_x = 4, dest_y = 4;

    map[start_x][start_y] = '*'; // Start point

    printf("Starting navigation from (%d, %d) to (%d, %d):\n", start_x, start_y, dest_x, dest_y);
    
    if (!navigate(map, start_x, start_y, dest_x, dest_y)) {
        printf("No path found from (%d, %d) to (%d, %d).\n", start_x, start_y, dest_x, dest_y);
    }
    
    return 0;
}