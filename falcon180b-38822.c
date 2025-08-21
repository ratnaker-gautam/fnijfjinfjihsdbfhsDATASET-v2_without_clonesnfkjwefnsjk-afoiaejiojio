//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_INTERVAL 5 // in seconds

typedef struct {
    int light;
    int duration;
} Light;

void set_light(Light* light, int new_light) {
    light->light = new_light;
}

void start_light(Light* light, int duration) {
    light->duration = duration;
}

bool is_light_red(int light) {
    return light == RED_LIGHT;
}

bool is_light_yellow(int light) {
    return light == YELLOW_LIGHT;
}

bool is_light_green(int light) {
    return light == GREEN_LIGHT;
}

void print_light(int light) {
    switch(light) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    Light light = {RED_LIGHT, 0};

    while(true) {
        if(light.duration == 0) {
            int new_light = rand() % 3;
            set_light(&light, new_light);
            start_light(&light, LIGHT_INTERVAL + rand() % 10);
        }
        else {
            light.duration--;
        }

        printf("Current light: ");
        print_light(light.light);
        printf("Duration: %d seconds\n", light.duration);

        sleep(1);
    }

    return 0;
}