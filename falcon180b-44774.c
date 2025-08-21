//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int interval;
    int duration;
} TrafficLight;

int main() {
    TrafficLight trafficLights[] = {
        {1000, 5000}, // green light for 5 seconds
        {2000, 2000}, // yellow light for 2 seconds
        {3000, 1000}, // red light for 1 second
    };

    int numTrafficLights = sizeof(trafficLights) / sizeof(TrafficLight);
    int currentLightIndex = 0;

    while (1) {
        for (int i = 0; i < numTrafficLights; i++) {
            if (i == currentLightIndex) {
                printf("Current light: %d\n", i + 1);
            } else {
                printf("Light %d: ", i + 1);
            }

            switch (trafficLights[i].duration) {
                case 5000:
                    printf("Green for 5 seconds\n");
                    break;
                case 2000:
                    printf("Yellow for 2 seconds\n");
                    break;
                case 1000:
                    printf("Red for 1 second\n");
                    break;
                default:
                    printf("Unknown duration\n");
            }
        }

        printf("\n");

        for (int i = 0; i < numTrafficLights; i++) {
            if (i == currentLightIndex) {
                printf("Current light: %d\n", i + 1);
            } else {
                printf("Light %d: ", i + 1);
            }

            switch (trafficLights[i].interval) {
                case 1000:
                    printf("Changes every 1 second\n");
                    break;
                case 2000:
                    printf("Changes every 2 seconds\n");
                    break;
                case 3000:
                    printf("Changes every 3 seconds\n");
                    break;
                default:
                    printf("Unknown interval\n");
            }
        }

        printf("\n");

        currentLightIndex++;
        if (currentLightIndex >= numTrafficLights) {
            currentLightIndex = 0;
        }

        sleep(1);
    }

    return 0;
}