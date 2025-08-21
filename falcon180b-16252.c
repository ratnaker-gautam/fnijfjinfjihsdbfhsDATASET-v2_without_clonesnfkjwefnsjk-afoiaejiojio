//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROADS 100
#define MAX_CROSSROADS 100
#define MAX_CARRIAGES 1000
#define DELAY 100000 // 100ms

struct Road {
    int length;
    int speed_limit;
    int traffic_light;
    struct Carriage *carriage;
};

struct Crossroad {
    struct Road road1;
    struct Road road2;
};

struct Carriage {
    int id;
    int speed;
    int position;
    int waiting_time;
    struct Road *road;
};

void init_road(struct Road *road, int length, int speed_limit) {
    road->length = length;
    road->speed_limit = speed_limit;
    road->traffic_light = 0;
    road->carriage = NULL;
}

void init_crossroad(struct Crossroad *crossroad) {
    init_road(&crossroad->road1, 0, 0);
    init_road(&crossroad->road2, 0, 0);
}

void init_carriage(struct Carriage *carriage, int id, int speed) {
    carriage->id = id;
    carriage->speed = speed;
    carriage->position = 0;
    carriage->waiting_time = 0;
    carriage->road = NULL;
}

void move_carriage(struct Carriage *carriage) {
    if (carriage->road == NULL)
        return;

    if (carriage->position >= carriage->road->length) {
        if (carriage->road->traffic_light == 0) {
            carriage->road->traffic_light = 1;
            printf("Carriage %d stopped at traffic light.\n", carriage->id);
        } else {
            printf("Carriage %d crashed!\n", carriage->id);
            exit(1);
        }
    } else {
        carriage->position += carriage->speed;
        printf("Carriage %d moved %d meters.\n", carriage->id, carriage->speed);
    }
}

int main() {
    srand(time(NULL));

    struct Road road1;
    init_road(&road1, 100, 50);

    struct Road road2;
    init_road(&road2, 200, 70);

    struct Crossroad crossroad;
    init_crossroad(&crossroad);

    crossroad.road1 = road1;
    crossroad.road2 = road2;

    struct Carriage carriage1;
    init_carriage(&carriage1, 1, 30);
    carriage1.road = &road1;

    struct Carriage carriage2;
    init_carriage(&carriage2, 2, 40);
    carriage2.road = &road2;

    while (1) {
        move_carriage(&carriage1);
        move_carriage(&carriage2);
        usleep(DELAY);
    }

    return 0;
}