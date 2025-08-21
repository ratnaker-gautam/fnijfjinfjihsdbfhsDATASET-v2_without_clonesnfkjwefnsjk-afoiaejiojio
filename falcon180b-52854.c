//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15
#define TOTAL_LIGHT_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)
#define NUM_CYCLES_BEFORE_YELLOW_LIGHT 3

// Define function prototypes
void initialize_traffic_light(void);
void update_traffic_light(void);
void print_traffic_light(void);

int main(void) {
    srand(time(NULL));
    initialize_traffic_light();

    while (1) {
        update_traffic_light();
        print_traffic_light();
        sleep(1);
    }

    return 0;
}

void initialize_traffic_light(void) {
    int light_state = rand() % 3; // Randomly choose initial light state
    printf("Initializing traffic light...\n");
    switch (light_state) {
        case 0:
            printf("Light is red.\n");
            break;
        case 1:
            printf("Light is yellow.\n");
            break;
        case 2:
            printf("Light is green.\n");
            break;
    }
}

void update_traffic_light(void) {
    static int num_cycles = 0; // Keep track of number of cycles
    num_cycles++;

    if (num_cycles % NUM_CYCLES_BEFORE_YELLOW_LIGHT == 0) {
        printf("Yellow light coming up!\n");
    }

    if (num_cycles >= TOTAL_LIGHT_DURATION) {
        num_cycles = 0;
    }
}

void print_traffic_light(void) {
    int light_state = rand() % 3; // Randomly choose current light state
    switch (light_state) {
        case 0:
            printf("Light is red.\n");
            break;
        case 1:
            printf("Light is yellow.\n");
            break;
        case 2:
            printf("Light is green.\n");
            break;
    }
}