//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t running = 1;

void handle_sigint(int sig) {
    running = 0;
}

void display_light(const char *light_color) {
    if (light_color == NULL) return;
    
    system("clear"); // Clear the terminal
    printf("\n");
    if (strcmp(light_color, "RED") == 0) {
        printf("\t\t     @@@     \n");
        printf("\t\t   @@@@@@@   \n");
        printf("\t\t @@@@@@@@@@@ \n");
        printf("\t\t     @@@     \n");
    } else {
        printf("\t\t             \n");
    }

    if (strcmp(light_color, "YELLOW") == 0) {
        printf("\t\t     @@@     \n");
        printf("\t\t   @@@@@@@   \n");
        printf("\t\t @@@@@@@@@@@ \n");
        printf("\t\t     @@@     \n");
    } else {
        printf("\t\t             \n");
    }

    if (strcmp(light_color, "GREEN") == 0) {
        printf("\t\t     @@@     \n");
        printf("\t\t   @@@@@@@   \n");
        printf("\t\t @@@@@@@@@@@ \n");
        printf("\t\t     @@@     \n");
    } else {
        printf("\t\t             \n");
    }

    printf("\t\t-------------\n");
    printf("\t\t  %s LIGHT   \n", light_color);
    printf("\t\t-------------\n");
}

int main() {
    signal(SIGINT, handle_sigint); // Capture CTRL+C to exit gracefully

    while (running) {
        display_light("RED");
        sleep(4); // Red light duration

        display_light("GREEN");
        sleep(4); // Green light duration

        display_light("YELLOW");
        sleep(2); // Yellow light duration
    }

    printf("Traffic light controller is shutting down...\n");
    return 0;
}