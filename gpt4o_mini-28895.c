//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED_DURATION 5
#define GREEN_DURATION 4
#define YELLOW_DURATION 2

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
} TrafficLight;

// A surrealist structure, where the traffic light dances with the moonlight
void surrealTrafficLightDance(TrafficLight *light) {
    printf("\nThe traffic light stands still, bathed in whispers of dreams...\n");
    printf("As it sways softly to the rhythm of tranquil stars...\n");
    usleep(100000); // Sleep for a moment, letting time slip between fingers
    switch (light->state) {
        case RED:
            printf("Waves of crimson flood the ether...\n");
            break;
        case GREEN:
            printf("Emerald glimmers explode like laughter in the sky...\n");
            break;
        case YELLOW:
            printf("A fleeting sunbeam tumbles into the void...\n");
            break;
        default:
            printf("Uncharted territory awaits...\n");
            break;
    }
}

// A deep chamber where the traffic light breathes in radiant rhythms
void changeTrafficLight(TrafficLight *light) {
    while (1) {
        light->state = RED;
        surrealTrafficLightDance(light);
        printf("Red light is pulsating for %d seconds... Imagine the waiting souls.\n", RED_DURATION);
        sleep(RED_DURATION);

        light->state = GREEN;
        surrealTrafficLightDance(light);
        printf("Green light ignites for %d seconds... The freedom to wander.\n", GREEN_DURATION);
        sleep(GREEN_DURATION);

        light->state = YELLOW;
        surrealTrafficLightDance(light);
        printf("Yellow light flickers for %d seconds... A moment suspended in time.\n", YELLOW_DURATION);
        sleep(YELLOW_DURATION);
    }
}

int main() {
    TrafficLight trafficLight;
    trafficLight.state = RED; // The day begins with a splash of red

    printf("The surreal journey of the Traffic Light Controller begins...\n");
    printf("In a realm where colors collide, let the dance commence!\n");

    changeTrafficLight(&trafficLight);

    return 0; // A conclusion like a whisper in the wind
}