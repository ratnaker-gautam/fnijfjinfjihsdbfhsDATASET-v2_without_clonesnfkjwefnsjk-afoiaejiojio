//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define RED 0
#define GREEN 1
#define YELLOW 2
#define LIGHT_COUNT 3

typedef struct {
    int color;
    int duration; // duration in seconds
} TrafficLight;

TrafficLight lights[LIGHT_COUNT] = {
    {RED, 30},    // 30 seconds for red
    {GREEN, 45},  // 45 seconds for green
    {YELLOW, 5}   // 5 seconds for yellow
};

volatile sig_atomic_t stopSignal = 0;

void handle_signal(int sig) {
    stopSignal = 1;
}

void display_light(int color) {
    switch (color) {
        case RED:
            printf("\rTraffic Light: RED   "); fflush(stdout);
            break;
        case GREEN:
            printf("\rTraffic Light: GREEN "); fflush(stdout);
            break;
        case YELLOW:
            printf("\rTraffic Light: YELLOW"); fflush(stdout);
            break;
        default:
            break;
    }
}

void run_traffic_light() {
    while (!stopSignal) {
        for (int i = 0; i < LIGHT_COUNT; i++) {
            display_light(lights[i].color);
            sleep(lights[i].duration);
        }
    }
}

void print_instructions() {
    printf("Traffic Light Controller\n");
    printf("Press Ctrl+C to stop the traffic light simulation.\n");
}

int main() {
    signal(SIGINT, handle_signal);

    print_instructions();

    run_traffic_light();
    
    printf("\nTraffic light simulation stopped.\n");
    return 0;
}