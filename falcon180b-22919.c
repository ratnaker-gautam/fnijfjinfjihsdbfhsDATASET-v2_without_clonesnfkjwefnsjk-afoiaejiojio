//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15

typedef struct {
    int current_light;
    int duration;
    int countdown;
} traffic_light;

void initialize_traffic_light(traffic_light* tl) {
    tl->current_light = RED_LIGHT;
    tl->duration = RED_LIGHT_DURATION;
    tl->countdown = tl->duration;
}

void change_light(traffic_light* tl) {
    if (tl->current_light == RED_LIGHT) {
        tl->current_light = YELLOW_LIGHT;
        tl->duration = YELLOW_LIGHT_DURATION;
        tl->countdown = tl->duration;
    } else if (tl->current_light == YELLOW_LIGHT) {
        tl->current_light = GREEN_LIGHT;
        tl->duration = GREEN_LIGHT_DURATION;
        tl->countdown = tl->duration;
    } else if (tl->current_light == GREEN_LIGHT) {
        tl->current_light = RED_LIGHT;
        tl->duration = RED_LIGHT_DURATION;
        tl->countdown = tl->duration;
    }
}

void update_traffic_light(traffic_light* tl) {
    if (tl->countdown > 0) {
        tl->countdown--;
    } else {
        change_light(tl);
    }
}

void print_traffic_light(traffic_light* tl) {
    if (tl->current_light == RED_LIGHT) {
        printf("STOP! ");
    } else if (tl->current_light == YELLOW_LIGHT) {
        printf("SLOW DOWN! ");
    } else if (tl->current_light == GREEN_LIGHT) {
        printf("GO! ");
    }
}

int main() {
    traffic_light tl;
    initialize_traffic_light(&tl);

    while (1) {
        printf("Current light: ");
        print_traffic_light(&tl);
        printf("Duration: %d seconds\n", tl.duration);

        update_traffic_light(&tl);

        sleep(1);
    }

    return 0;
}