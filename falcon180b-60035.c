//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROADS 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define LIGHT_DURATION 10

struct Road {
    int id;
    int light;
    int duration;
    int countdown;
};

void initRoads(struct Road *roads) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].id = i + 1;
        roads[i].light = RED_LIGHT;
        roads[i].duration = LIGHT_DURATION;
        roads[i].countdown = roads[i].duration;
    }
}

void updateLights(struct Road *roads) {
    for (int i = 0; i < MAX_ROADS; i++) {
        if (roads[i].light == RED_LIGHT) {
            roads[i].light = GREEN_LIGHT;
        } else if (roads[i].light == GREEN_LIGHT) {
            roads[i].light = YELLOW_LIGHT;
        } else if (roads[i].light == YELLOW_LIGHT) {
            roads[i].light = RED_LIGHT;
        }

        if (roads[i].countdown > 0) {
            roads[i].countdown--;
        } else {
            roads[i].countdown = roads[i].duration;
        }
    }
}

void printLights(struct Road *roads) {
    for (int i = 0; i < MAX_ROADS; i++) {
        switch (roads[i].light) {
            case RED_LIGHT:
                printf("Road %d: Red light\n", roads[i].id);
                break;
            case YELLOW_LIGHT:
                printf("Road %d: Yellow light\n", roads[i].id);
                break;
            case GREEN_LIGHT:
                printf("Road %d: Green light\n", roads[i].id);
                break;
            case PEDESTRIAN_LIGHT:
                printf("Road %d: Pedestrian light\n", roads[i].id);
                break;
        }
    }
}

void main() {
    srand(time(NULL));
    struct Road roads[MAX_ROADS];
    initRoads(roads);

    while (1) {
        updateLights(roads);
        printLights(roads);
        sleep(1);
    }
}