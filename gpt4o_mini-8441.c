//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

typedef enum { RED, YELLOW, GREEN } TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration;
} TrafficLight;

void displayTrafficLight(TrafficLight light) {
    switch (light.state) {
        case RED:
            printf("\033[31m"); // Set text color to red
            printf("  ______  \n");
            printf(" |      | \n");
            printf(" | RED  | \n");
            printf(" |______| \n\n");
            break;
        case YELLOW:
            printf("\033[33m"); // Set text color to yellow
            printf("  ______  \n");
            printf(" |      | \n");
            printf(" | YELLOW| \n");
            printf(" |______| \n\n");
            break;
        case GREEN:
            printf("\033[32m"); // Set text color to green
            printf("  ______  \n");
            printf(" |      | \n");
            printf(" | GREEN | \n");
            printf(" |______| \n\n");
            break;
    }
    printf("\033[0m"); // Reset text color
}

void danceOfTheLights(TrafficLight *light) {
    for (int i = 0; i < 3; i++) {
        switch (i) {
            case 0:
                light->state = RED;
                light->duration = 10;
                break;
            case 1:
                light->state = GREEN;
                light->duration = 8;
                break;
            case 2:
                light->state = YELLOW;
                light->duration = 4;
                break;
        }
        displayTrafficLight(*light);
        for (int j = light->duration; j > 0; j--) {
            printf("Time remaining: %d seconds\n", j);
            sleep(1);
        }
    }
}

int cloudedVision() {
    return rand() % 5 == 0; // 20% chance of cloudiness
}

void surrealTrafficLightController() {
    TrafficLight light;
    srand(time(NULL));

    while (1) {
        if (cloudedVision()) {
            printf("The sky releases a whimsical fog that bewilders the passersby.\n");
            for (int k = 0; k < 3; k++) {
                printf("The breath of the wind is felt, time flows like syrup.\n");
                sleep(2);
            }
        }
        danceOfTheLights(&light);
        printf("A pebble fell from the sky, painting the world with lunacy.\n");
        sleep(1);
    }
}

int main() {
    printf("Welcome to the Realm of Eternal Traffic Lights!\n");
    surrealTrafficLightController();
    return 0; // This line may never be reached due to the perpetual dance of lights
}