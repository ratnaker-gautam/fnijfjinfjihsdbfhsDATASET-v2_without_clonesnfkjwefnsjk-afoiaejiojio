//LLAMA2-13B DATASET v1.0 Category: Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 10
#define M 5

// Define a struct to represent a node in the maze
typedef struct {
    int x;
    int y;
    char direction;
} node_t;

// Define a function to generate a random node
node_t* generate_node() {
    int x = rand() % N;
    int y = rand() % N;
    char direction = 'U'; // default direction is up
    if (rand() % 2) {
        direction = 'L'; // 50% chance of left turn
    } else {
        direction = 'R'; // 50% chance of right turn
    }
    return (node_t*) malloc(sizeof(node_t));
}

// Define a function to move the player in a given direction
void move(node_t* current, char direction) {
    if (direction == 'U') {
        current->y++;
    } else if (direction == 'D') {
        current->y--;
    } else if (direction == 'L') {
        current->x--;
    } else if (direction == 'R') {
        current->x++;
    }
}

// Define a function to print the maze
void print_maze(node_t* start) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (start == NULL) {
                printf(".");
            } else if (start->x == i && start->y == j) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Define the main function
int main() {
    // Generate the starting node
    node_t* start = generate_node();

    // Print the maze
    print_maze(start);

    // Start the game loop
    while (1) {
        // Get the player's input
        char direction = getchar();

        // Move the player in the given direction
        move(start, direction);

        // Check if the player has reached the goal
        if (start->x == M && start->y == M) {
            printf("You won! Congratulations!\n");
            break;
        }

        // Print the updated maze
        print_maze(start);
    }

    return 0;
}