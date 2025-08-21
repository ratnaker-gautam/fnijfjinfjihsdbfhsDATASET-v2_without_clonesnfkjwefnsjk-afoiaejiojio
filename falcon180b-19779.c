//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT_ON 4
#define PEDESTRIAN_LIGHT_OFF 5

// Function prototypes
void initialize();
void change_light(int new_light);
void pedestrian_light_on();
void pedestrian_light_off();
void simulate_traffic();

int main() {
    srand(time(NULL));
    initialize();
    while (true) {
        simulate_traffic();
    }
    return 0;
}

void initialize() {
    int random_light = rand() % 3;
    change_light(random_light);
}

void change_light(int new_light) {
    printf("The traffic light has changed to %s\n", new_light == RED_LIGHT? "red" : new_light == YELLOW_LIGHT? "yellow" : "green");
}

void pedestrian_light_on() {
    printf("The pedestrian light is on\n");
}

void pedestrian_light_off() {
    printf("The pedestrian light is off\n");
}

void simulate_traffic() {
    int new_light = rand() % 3;
    if (new_light == RED_LIGHT) {
        printf("All vehicles must stop\n");
    } else if (new_light == YELLOW_LIGHT) {
        printf("Vehicles should prepare to stop\n");
    } else if (new_light == GREEN_LIGHT) {
        printf("Vehicles can proceed\n");
    }
    change_light(new_light);
    int pedestrian_light_status = rand() % 2;
    if (pedestrian_light_status == PEDESTRIAN_LIGHT_ON) {
        pedestrian_light_on();
    } else {
        pedestrian_light_off();
    }
}