//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 512
#define MAP_HEIGHT 512

#define NUM_WAYPOINTS 10

typedef struct waypoint {
    int x;
    int y;
    char name[20];
} waypoint;

waypoint waypoints[NUM_WAYPOINTS] = {
    {256, 256, "Starting point"},
    {128, 128, "First waypoint"},
    {64, 64, "Second waypoint"},
    {32, 32, "Third waypoint"},
    {16, 16, "Fourth waypoint"},
    {8, 8, "Fifth waypoint"},
    {4, 4, "Sixth waypoint"},
    {2, 2, "Seventh waypoint"},
    {1, 1, "Final destination"},
    {0, 0, "End"}
};

void draw_map(int x, int y) {
    int i, j;
    for (i = 0; i < MAP_WIDTH; i++) {
        for (j = 0; j < MAP_HEIGHT; j++) {
            if (x == i && y == j) {
                printf("X ");
            } else if (waypoints[0].x == i && waypoints[0].y == j) {
                printf("S ");
            } else if (waypoints[NUM_WAYPOINTS - 1].x == i && waypoints[NUM_WAYPOINTS - 1].y == j) {
                printf("E ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int current_x = waypoints[0].x;
    int current_y = waypoints[0].y;
    int destination_x = waypoints[NUM_WAYPOINTS - 1].x;
    int destination_y = waypoints[NUM_WAYPOINTS - 1].y;

    while (current_x != destination_x || current_y != destination_y) {
        int direction = rand() % 4;
        switch (direction) {
            case 0:
                current_x++;
                break;
            case 1:
                current_y++;
                break;
            case 2:
                current_x--;
                break;
            case 3:
                current_y--;
                break;
        }

        draw_map(current_x, current_y);
        printf("Current location: (%d, %d)\n", current_x, current_y);
        printf("Destination location: (%d, %d)\n", destination_x, destination_y);
        printf("\n");
    }

    draw_map(destination_x, destination_y);
    printf("Congratulations! You have reached your destination!\n");

    return 0;
}