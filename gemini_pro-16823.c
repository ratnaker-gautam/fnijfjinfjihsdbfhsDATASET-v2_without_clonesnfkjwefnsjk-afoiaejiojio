//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
// Dr. Watson enters the fog-bound moors to assist his esteemed companion, Sherlock Holmes.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Size of the moor (grid)
#define MOOR_SIZE 100

// Represent the moor as a 2D array of chars: '.' for open, '#' for blocked
char moor[MOOR_SIZE][MOOR_SIZE];

// Current position of Dr. Watson (x, y)
int watson_x, watson_y;

// Mark the entrance to the moor with 'E'
void mark_entrance() {
    moor[0][0] = 'E';
}

// Generate the moor randomly with a probability of 'p' for blocking
void generate_moor(double p) {
    for (int i = 0; i < MOOR_SIZE; i++) {
        for (int j = 0; j < MOOR_SIZE; j++) {
            moor[i][j] = (rand() < RAND_MAX * p) ? '#' : '.';
        }
    }
}

// Print the moor to the console
void print_moor() {
    for (int i = 0; i < MOOR_SIZE; i++) {
        for (int j = 0; j < MOOR_SIZE; j++) {
            printf("%c ", moor[i][j]);
        }
        printf("\n");
    }
}

// Move Dr. Watson one step in a given direction
void move_watson(char direction) {
    switch (direction) {
        case 'N':
            watson_y--;
            break;
        case 'S':
            watson_y++;
            break;
        case 'W':
            watson_x--;
            break;
        case 'E':
            watson_x++;
            break;
    }
}

// Check if Dr. Watson can move in a given direction
int can_move(char direction) {
    switch (direction) {
        case 'N':
            return watson_y > 0 && moor[watson_y - 1][watson_x] != '#';
        case 'S':
            return watson_y < MOOR_SIZE - 1 && moor[watson_y + 1][watson_x] != '#';
        case 'W':
            return watson_x > 0 && moor[watson_y][watson_x - 1] != '#';
        case 'E':
            return watson_x < MOOR_SIZE - 1 && moor[watson_y][watson_x + 1] != '#';
    }
    return 0;
}

// Retrieve directions from Sherlock Holmes as a string
char* get_directions() {
    printf("Dr. Watson, could you kindly provide me with the directions you have gathered from your esteemed companion, Mr. Holmes?\n");
    char* directions = malloc(1000);
    scanf("%s", directions);
    return directions;
}

// Function that simulates Dr. Watson's journey through the treacherous moor
void simulate_watson() {
    char* directions = get_directions();

    // Iterate through the directions and move Dr. Watson accordingly
    for (int i = 0; directions[i] != '\0'; i++) {
        if (can_move(directions[i])) {
            move_watson(directions[i]);
        } else {
            printf("Dr. Watson encountered an obstacle. Adjust the probability of blocking when generating the moor to facilitate his passage.\n");
            break;
        }
    }

    free(directions);
}

// Main function simulating the fog-bound moor scenario
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Mark the entrance to the moor
    mark_entrance();

    // Generate the moor with a probability of blocking of 0.3 (adjustable)
    generate_moor(0.3);

    // Print the initial state of the moor
    printf("Initial state of the moor:\n");
    print_moor();

    // Simulate Dr. Watson's journey
    simulate_watson();

    return 0;
}