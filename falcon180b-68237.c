//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_INTERVAL 10 // in seconds

void init_lights();
void change_light(int light_id);

int main() {
    srand(time(NULL));
    init_lights();

    while (1) {
        change_light(rand() % 5);
        sleep(LIGHT_CHANGE_INTERVAL);
    }

    return 0;
}

void init_lights() {
    printf("Initializing lights...\n");
    printf("Light 1 (north-south): ");
    change_light(1);
    printf("Light 2 (east-west): ");
    change_light(2);
    printf("Light 3 (pedestrian crossing): ");
    change_light(3);
}

void change_light(int light_id) {
    switch (light_id) {
        case 1:
            printf("Changing to red light...\n");
            break;
        case 2:
            printf("Changing to yellow light...\n");
            break;
        case 3:
            printf("Changing to green light...\n");
            break;
        case 4:
            printf("Changing to pedestrian crossing...\n");
            break;
        default:
            printf("Invalid light ID.\n");
    }
}