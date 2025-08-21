//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>

#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 25
#define YELLOW_LIGHT_DURATION 5

#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2

int current_light = RED_LIGHT;
int next_light = GREEN_LIGHT;

void change_light(int light) {
    current_light = light;
    printf("Current light: %d\n", current_light);
}

void set_next_light(int light) {
    next_light = light;
    printf("Next light: %d\n", next_light);
}

void signal_handler(int signal) {
    if (signal == SIGALRM) {
        change_light(next_light);
        set_next_light((current_light + 1) % 3);
    }
}

int main() {
    signal(SIGALRM, signal_handler);
    srand(time(NULL));
    int random_light = rand() % 3;
    set_next_light(random_light);
    alarm(GREEN_LIGHT_DURATION);
    while (1) {
        sleep(1);
        printf("Current light: %d\n", current_light);
        if (current_light == RED_LIGHT) {
            printf("Stop!\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("Go!\n");
        } else {
            printf("Slow down!\n");
        }
    }
    return 0;
}