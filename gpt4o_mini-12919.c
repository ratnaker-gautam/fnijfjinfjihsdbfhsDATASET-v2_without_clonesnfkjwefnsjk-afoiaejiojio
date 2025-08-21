//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>  
#include <stdlib.h>  
#include <unistd.h>  
#include <signal.h>  
#include <stdbool.h>  

// Traffic Light States  
typedef enum {RED, GREEN, YELLOW} LightState;  

// Traffic Light Structure  
typedef struct {  
    LightState state;  
    int duration;  
} TrafficLight;  

// Function Prototypes  
void init_traffic_light(TrafficLight *light, LightState state, int duration);  
void change_light(TrafficLight *light);  
void print_light_state(TrafficLight *light);  
void handle_sigint(int sig);  

bool running = true;  

int main() {  
    // Set the signal handler for cleanup  
    signal(SIGINT, handle_sigint);  

    // Initialize traffic light  
    TrafficLight light;  
    init_traffic_light(&light, RED, 5);  

    // Main Program Loop  
    while (running) {  
        // Print current state  
        print_light_state(&light);  

        // Sleep for the duration of the current light state  
        sleep(light.duration);  

        // Change the light to the next state  
        change_light(&light);  
    }  

    return 0;  
}  

// Function Definitions  
void init_traffic_light(TrafficLight *light, LightState state, int duration) {  
    light->state = state;  
    light->duration = duration;  
}  

void change_light(TrafficLight *light) {  
    switch (light->state) {  
        case RED:  
            light->state = GREEN;  
            light->duration = 5;  
            break;  
        case GREEN:  
            light->state = YELLOW;  
            light->duration = 2;  
            break;  
        case YELLOW:  
            light->state = RED;  
            light->duration = 5;  
            break;  
    }  
}  

void print_light_state(TrafficLight *light) {  
    switch (light->state) {  
        case RED:  
            printf("🚦 RED Light: Stop (Duration: %d seconds)\n", light->duration);  
            break;  
        case GREEN:  
            printf("🚦 GREEN Light: Go (Duration: %d seconds)\n", light->duration);  
            break;  
        case YELLOW:  
            printf("🚦 YELLOW Light: Caution (Duration: %d seconds)\n", light->duration);  
            break;  
    }  
}  

void handle_sigint(int sig) {  
    running = false;  
    printf("\nTraffic Light Controller stopping...\n");  
    exit(0);  
}