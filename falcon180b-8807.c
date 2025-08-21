//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define INTERSECTION_SIZE 5

struct light {
    int state;
    time_t last_change;
};

struct intersection {
    struct light lights[INTERSECTION_SIZE];
};

void initialize_intersection(struct intersection *intersection) {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        intersection->lights[i].state = RED_LIGHT;
        intersection->lights[i].last_change = time(NULL);
    }
}

void change_light(struct intersection *intersection, int light_index, int new_state) {
    intersection->lights[light_index].state = new_state;
    intersection->lights[light_index].last_change = time(NULL);
}

int main() {
    struct intersection intersection;
    initialize_intersection(&intersection);

    while (1) {
        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            if (intersection.lights[i].state == RED_LIGHT) {
                if (difftime(time(NULL), intersection.lights[i].last_change) >= 30) {
                    change_light(&intersection, i, GREEN_LIGHT);
                }
            } else if (intersection.lights[i].state == GREEN_LIGHT) {
                if (difftime(time(NULL), intersection.lights[i].last_change) >= 20) {
                    change_light(&intersection, i, YELLOW_LIGHT);
                }
            } else if (intersection.lights[i].state == YELLOW_LIGHT) {
                if (difftime(time(NULL), intersection.lights[i].last_change) >= 5) {
                    change_light(&intersection, i, RED_LIGHT);
                }
            }
        }
    }

    return 0;
}