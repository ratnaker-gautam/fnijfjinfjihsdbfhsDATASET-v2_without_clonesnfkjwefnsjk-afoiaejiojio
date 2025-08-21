//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_PLANES 10
#define NUM_CAROUSELS 5
#define BAG_SIZE 50
#define PLANE_CAPACITY 500
#define CAROUSEL_CAPACITY 100

typedef struct {
    int id;
    int destination;
    int carousel;
    int plane;
} Bag;

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_PLANES + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].plane = -1;
    }

    int planes[NUM_PLANES];
    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i] = -1;
    }

    int carousels[NUM_CAROUSELS];
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }

    int current_plane = 1;
    int current_carousel = 0;

    while (1) {
        printf("Plane %d arrived at carousel %d\n", current_plane, current_carousel);

        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].destination == current_plane && bags[i].carousel == current_carousel) {
                if (bags[i].plane == -1) {
                    bags[i].plane = current_plane;
                    printf("Bag %d loaded onto plane %d\n", i + 1, current_plane);
                }
            }
        }

        for (int i = 0; i < NUM_PLANES; i++) {
            if (planes[i] == -1 && current_plane == i + 1) {
                planes[i] = current_plane;
                printf("Plane %d assigned to carousel %d\n", current_plane, current_carousel);
                break;
            }
        }

        current_plane++;
        if (current_plane > NUM_PLANES) {
            current_plane = 1;
        }

        if (current_carousel == NUM_CAROUSELS - 1) {
            current_carousel = 0;
        } else {
            current_carousel++;
        }
    }

    return 0;
}