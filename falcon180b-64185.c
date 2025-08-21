//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define MAX_LIGHTS 20

int light_states[MAX_LIGHTS];
int num_lights;

void init_lights(int num) {
    num_lights = num;
    for (int i = 0; i < num_lights; i++) {
        light_states[i] = RED;
    }
}

void change_light(int light_num, int new_state) {
    if (light_num >= 0 && light_num < num_lights) {
        light_states[light_num] = new_state;
    } else {
        printf("Invalid light number\n");
    }
}

void print_lights() {
    for (int i = 0; i < num_lights; i++) {
        printf("%d ", light_states[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int num_lights = rand() % MAX_LIGHTS + 1;
    init_lights(num_lights);

    while (1) {
        int light_num = rand() % num_lights;
        int new_state = rand() % 5;
        change_light(light_num, new_state);
        print_lights();
        sleep(1);
    }

    return 0;
}