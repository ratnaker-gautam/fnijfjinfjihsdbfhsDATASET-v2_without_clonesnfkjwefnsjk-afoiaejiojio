//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

enum State { RED, GREEN, YELLOW };

struct TrafficLight {
    enum State state;
    int cycle_time; // time in seconds
    char *color_name;
};

void change_state(struct TrafficLight *light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            light->color_name = "Emerald Elegance, Glimmering Green";
            light->cycle_time = 30; // minutes or moments, who can tell?
            break;
        case GREEN:
            light->state = YELLOW;
            light->color_name = "Dizzying Yellow, Like an Overcooked Egg";
            light->cycle_time = 5;  // seconds, or perhaps eons in a dream?
            break;
        case YELLOW:
            light->state = RED;
            light->color_name = "Crimson Conundrum, Infamous Red";
            light->cycle_time = 25; // any number, lost in the tapestry of time
            break;
    }
}

void display_state(struct TrafficLight *light) {
    printf("The traffic light shines: '%s'\n", light->color_name);
    printf("Cycle time: %d second%s.\n", light->cycle_time, light->cycle_time > 1 ? "s" : "");
    printf("The light hums a tune, a melody only vehicles can hear...\n");
}

void linger_in_silence(int seconds) {
    for (int i = 0; i < seconds; i++) {
        printf("Tick...\n");
        sleep(1);
    }
}

int main(void) {
    struct TrafficLight light;
    
    light.state = RED;
    light.color_name = "Crimson Conundrum, Infamous Red";
    light.cycle_time = 25;

    printf("In the intersection of dreams and reality, the traffic light awakes...\n");

    while (1) {
        display_state(&light);
        linger_in_silence(light.cycle_time);
        change_state(&light);
        
        if (light.state == GREEN) {
            printf("Cars feel alive, a symphony of engines...\n");
        } else if (light.state == YELLOW) {
            printf("A whimsical pause, as indecision dances in the street...\n");
        } else if (light.state == RED) {
            printf("A stopping sigh, cars bottled up like wishes...\n");
        }
    }

    return 0;
}