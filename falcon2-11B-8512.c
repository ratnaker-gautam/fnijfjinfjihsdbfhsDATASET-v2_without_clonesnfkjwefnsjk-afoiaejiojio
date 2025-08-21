//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[]) {
    srand(time(NULL));

    int rows = 10;
    int cols = 10;
    int walls[rows][cols];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            walls[i][j] = rand() % 2;
        }
    }

    printf("Let's explore our brand new maze!\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (walls[i][j] == 1) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (walls[i][j] == 1) {
                printf("+");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("\n");

    printf("Let's navigate this maze!\n");

    int start_x = rand() % cols;
    int start_y = rand() % rows;

    int current_x = start_x;
    int current_y = start_y;

    int goal_x = rand() % cols;
    int goal_y = rand() % rows;

    while (current_x!= goal_x || current_y!= goal_y) {
        if (current_x == start_x && current_y == start_y) {
            printf("You've reached the starting point!\n");
        } else if (current_x == goal_x && current_y == goal_y) {
            printf("Congratulations! You've reached the goal!\n");
        } else if (walls[current_y][current_x] == 1) {
            printf("You hit a wall! Try again!\n");
        } else {
            int next_x = (current_x + 1) % cols;
            int next_y = (current_y + 1) % rows;

            if (next_x == start_x && next_y == start_y) {
                printf("You've reached the starting point again!\n");
            } else if (next_x == goal_x && next_y == goal_y) {
                printf("Congratulations! You've reached the goal again!\n");
            } else if (walls[next_y][next_x] == 1) {
                printf("You hit a wall! Try again!\n");
            } else {
                current_x = next_x;
                current_y = next_y;
            }
        }
    }

    return 0;
}