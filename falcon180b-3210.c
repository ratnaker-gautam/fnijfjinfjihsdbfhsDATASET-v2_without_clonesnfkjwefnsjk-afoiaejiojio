//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define BLINKING_YELLOW_LIGHT 5

// Function prototypes
void initialize_lights(void);
void change_light(int light_type);
void pedestrian_light(void);
void count_down_timer(int seconds);

int main() {
    srand(time(NULL));
    initialize_lights();

    while(1) {
        int light_type = rand() % 6;
        change_light(light_type);
        printf("Current light: ");
        switch(light_type) {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian\n");
                break;
            case BLINKING_YELLOW_LIGHT:
                printf("Blinking Yellow\n");
                break;
            default:
                printf("Unknown\n");
        }
        sleep(5);
    }

    return 0;
}

void initialize_lights(void) {
    printf("Initializing lights...\n");
    printf("Red light initialized.\n");
    printf("Yellow light initialized.\n");
    printf("Green light initialized.\n");
    printf("Pedestrian light initialized.\n");
}

void change_light(int light_type) {
    switch(light_type) {
        case RED_LIGHT:
            printf("Changing to red light...\n");
            break;
        case YELLOW_LIGHT:
            printf("Changing to yellow light...\n");
            break;
        case GREEN_LIGHT:
            printf("Changing to green light...\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("Changing to pedestrian light...\n");
            break;
        case BLINKING_YELLOW_LIGHT:
            printf("Changing to blinking yellow light...\n");
            break;
        default:
            printf("Unknown light type.\n");
    }
}

void pedestrian_light(void) {
    printf("Pedestrian light activated.\n");
}

void count_down_timer(int seconds) {
    for(int i = seconds; i >= 1; i--) {
        printf("%d...\n", i);
        sleep(1);
    }
    printf("GO!\n");
}