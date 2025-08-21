//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

int current_light = RED_LIGHT;
int cycle_time = 10; // in seconds

void change_light(int new_light) {
    current_light = new_light;
    printf("Current light: ");
    switch(current_light) {
        case RED_LIGHT:
            printf("red\n");
            break;
        case YELLOW_LIGHT:
            printf("yellow\n");
            break;
        case GREEN_LIGHT:
            printf("green\n");
            break;
        default:
            printf("unknown\n");
            break;
    }
}

void cycle_lights() {
    int i;
    for(i = 0; i < cycle_time; i++) {
        change_light(current_light + 1);
        sleep(1);
    }
    change_light(RED_LIGHT);
}

void signal_handler(int signum) {
    if(signum == SIGINT) {
        printf("Interrupted!\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    printf("Starting traffic light controller...\n");
    while(1) {
        cycle_lights();
    }
    return 0;
}