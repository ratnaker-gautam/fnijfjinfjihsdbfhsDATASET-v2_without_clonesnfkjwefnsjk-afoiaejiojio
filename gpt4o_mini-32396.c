//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define RED_DURATION 10    // Duration for the red light
#define GREEN_DURATION 8   // Duration for the green light
#define YELLOW_DURATION 2  // Duration for the yellow light

typedef struct {
    char* color;
    int duration;
} TrafficLight;

TrafficLight light;

void* runTrafficLight(void* arg) {
    while (1) {
        // Red Light
        light.color = "Red";
        light.duration = RED_DURATION;
        printf("Light is now %s. Time: %d seconds\n", light.color, light.duration);
        sleep(light.duration);

        // Green Light
        light.color = "Green";
        light.duration = GREEN_DURATION;
        printf("Light is now %s. Time: %d seconds\n", light.color, light.duration);
        sleep(light.duration);
        
        // Yellow Light
        light.color = "Yellow";
        light.duration = YELLOW_DURATION;
        printf("Light is now %s. Time: %d seconds\n", light.color, light.duration);
        sleep(light.duration);
    }
}

void setup() {
    light.color = "Red";
    light.duration = RED_DURATION;
}

int main() {
    pthread_t trafficLightThread;

    // Set up initial traffic light state
    setup();
    
    // Create the traffic light thread
    if (pthread_create(&trafficLightThread, NULL, runTrafficLight, NULL) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    printf("The wasteland is devoid of order. A broken traffic light struggles to maintain the remnants of civilization.\n");
    printf("A flicker of red in the distance—a guardian against chaos in this post-apocalyptic world.\n");

    // Simulate user interaction
    while (1) {
        char input[10];
        printf("Press 's' to stop the light and 'r' to restart it (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        if (input[0] == 's') {
            printf("Stopping the traffic light...\n");
            // For simplicity, stop the traffic light thread gracefully
            pthread_cancel(trafficLightThread);
            break;
        } else if (input[0] == 'r') {
            printf("Restarting the traffic light...\n");
            pthread_create(&trafficLightThread, NULL, runTrafficLight, NULL);
        } else if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the program\n");
            pthread_cancel(trafficLightThread);
            break;
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }

    printf("The remnants of the traffic light flicker one last time...\n");
    return 0;
}