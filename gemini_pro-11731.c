//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define GREEN  "\033[0;32m"
#define YELLOW "\033[0;33m"
#define RED    "\033[0;31m"
#define RESET  "\033[0m"

typedef enum {
    GREEN_LIGHT,
    YELLOW_LIGHT,
    RED_LIGHT
} light_state;

void set_light(light_state state);
void traffic_light_controller(int);

int main() {
    srand(time(NULL));
    signal(SIGINT, traffic_light_controller);
    while (1) {
        sleep(rand() % 10);
    }
    return 0;
}

void set_light(light_state state) {
    switch (state) {
        case GREEN_LIGHT:
            printf(GREEN "GREEN" RESET);
            break;
        case YELLOW_LIGHT:
            printf(YELLOW "YELLOW" RESET);
            break;
        case RED_LIGHT:
            printf(RED "RED" RESET);
            break;
    }
    fflush(stdout);
}

void traffic_light_controller(int signum) {
    light_state state = rand() % 3;
    set_light(state);
}