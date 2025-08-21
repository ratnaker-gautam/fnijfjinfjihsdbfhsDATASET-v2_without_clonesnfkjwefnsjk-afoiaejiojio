//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 8
#define COLS 20
#define BLOCK_SIZE 2
#define MAX_BLOCKS (COLS / BLOCK_SIZE)

// Function to print the maze
void print_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to generate a random maze
void generate_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

// Function to count the number of blocks in the maze
int count_blocks(char maze[ROWS][COLS]) {
    int count = 0;
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == '.') {
                count++;
            }
        }
    }
    return count;
}

// Function to generate ASCII art based on the maze
void generate_art(char maze[ROWS][COLS]) {
    int i, j;
    int count = count_blocks(maze);

    printf("Blocks: %d\n", count);

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == '.') {
                printf("  ");
            } else {
                printf("##");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);

    print_maze(maze);
    generate_art(maze);

    return 0;
}