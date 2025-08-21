//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int green_time;
    int yellow_time;
    int red_time;
} TrafficLightConfig;

void traffic_light_controller(TrafficLightConfig* config) {
    srand(time(NULL));
    int current_light = rand() % 3;

    while (1) {
        printf("Current light: %d\n", current_light);

        switch (current_light) {
            case 0:
                printf("Green light on\n");
                sleep(config->green_time);
                current_light = 1;
                break;
            case 1:
                printf("Yellow light on\n");
                sleep(config->yellow_time);
                current_light = 2;
                break;
            case 2:
                printf("Red light on\n");
                sleep(config->red_time);
                current_light = 0;
                break;
            default:
                printf("Error: Invalid light\n");
        }
    }
}

int main() {
    TrafficLightConfig config = {
       .green_time = 5,
       .yellow_time = 2,
       .red_time = 7
    };

    traffic_light_controller(&config);

    return 0;
}