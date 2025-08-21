//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define RED_LIGHT_TIME 10
#define GREEN_LIGHT_TIME 30
#define WAIT_TIME 1

enum direction {
    NORTH,
    SOUTH,
    EAST,
    WEST
};

enum state {
    RED,
    GREEN
};

struct intersection {
    int row;
    int col;
    enum direction direction;
    enum state state;
    int wait_time;
};

int generate_intersections(struct intersection intersections[MAX_ROWS][MAX_COLS]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            intersections[i][j].row = i;
            intersections[i][j].col = j;
            intersections[i][j].direction = (enum direction) rand() % 4;
            intersections[i][j].state = RED;
            intersections[i][j].wait_time = WAIT_TIME;
        }
    }
    return 0;
}

int main() {
    struct intersection intersections[MAX_ROWS][MAX_COLS];
    generate_intersections(intersections);

    int row = 0;
    int col = 0;

    while (1) {
        system("clear");
        printf("Enter row and column position: ");
        scanf("%d %d", &row, &col);

        struct intersection *current_intersection = &intersections[row][col];

        if (current_intersection->state == RED) {
            printf("Intersection is red. Please wait.\n");
        } else if (current_intersection->state == GREEN) {
            printf("Intersection is green. You may proceed.\n");
        }

        if (current_intersection->wait_time > 0) {
            printf("Please wait %d seconds.\n", current_intersection->wait_time);
        } else {
            current_intersection->state = (current_intersection->state == RED)? GREEN : RED;
            current_intersection->wait_time = (current_intersection->state == RED)? RED_LIGHT_TIME : GREEN_LIGHT_TIME;
        }

        sleep(1);
    }

    return 0;
}