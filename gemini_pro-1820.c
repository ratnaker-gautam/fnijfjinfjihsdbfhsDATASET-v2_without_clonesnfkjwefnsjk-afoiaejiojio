//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define NSEC (1000000000L / 60) // 60 Hz

static int light_state = RED_LIGHT;
static int pedestrian_button = 0;

static void handle_signal(int signum) {
    switch (signum) {
        case SIGUSR1:
            light_state = (light_state + 1) % 3;
            break;
        case SIGUSR2:
            pedestrian_button = 1;
            break;
    }
}

int main(void) {
    struct sigaction sa;

    sa.sa_handler = handle_signal;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    if (sigaction(SIGUSR2, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("RED LIGHT\n");
                nanosleep(&(struct timespec){.tv_sec = 10, .tv_nsec = 0}, NULL);
                break;
            case YELLOW_LIGHT:
                printf("YELLOW LIGHT\n");
                nanosleep(&(struct timespec){.tv_sec = 2, .tv_nsec = 0}, NULL);
                break;
            case GREEN_LIGHT:
                printf("GREEN LIGHT\n");
                nanosleep(&(struct timespec){.tv_sec = 15, .tv_nsec = 0}, NULL);
                break;
        }

        if (pedestrian_button) {
            printf("PEDESTRIAN BUTTON PRESSED\n");
            nanosleep(&(struct timespec){.tv_sec = 5, .tv_nsec = 0}, NULL);
            pedestrian_button = 0;
        }
    }

    return 0;
}