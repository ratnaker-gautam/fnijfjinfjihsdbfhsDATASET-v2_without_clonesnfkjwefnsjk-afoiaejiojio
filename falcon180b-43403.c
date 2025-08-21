//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS]; // Create a 2D array to hold the map

void generate_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#'; // Randomly generate walls and empty spaces
        }
    }
    map[0][0] = '.'; // Set the starting point to an empty space
}

void print_map() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    generate_map();
    print_map();

    char move;
    while (1) {
        printf("Enter your move (w/a/s/d): ");
        scanf("%c", &move);

        int new_row = 0, new_col = 0;
        switch (move) {
            case 'w':
                new_row--;
                break;
            case 'a':
                new_col--;
                break;
            case's':
                new_row++;
                break;
            case 'd':
                new_col++;
                break;
            default:
                printf("Invalid move.\n");
                continue;
        }

        if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && map[new_row][new_col]!= '#') {
            map[new_row][new_col] = '@'; // Move the player to the new location
            map[0][0] = '.'; // Reset the starting point
        } else {
            printf("Invalid move.\n");
        }

        print_map();
    }

    return 0;
}