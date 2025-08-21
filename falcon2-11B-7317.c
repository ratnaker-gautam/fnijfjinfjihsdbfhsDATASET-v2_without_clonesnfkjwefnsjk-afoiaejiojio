//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

void handle_sigint() {
    printf("Program terminated.\n");
    exit(0);
}

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        signal(SIGINT, handle_sigint);
        printf("Child process started.\n");

        // Traffic light controller
        srand(time(NULL));
        int red_light = rand() % 10;
        int yellow_light = rand() % 10;
        int green_light = rand() % 10;

        printf("Red light: %d\n", red_light);
        printf("Yellow light: %d\n", yellow_light);
        printf("Green light: %d\n", green_light);

        while (1) {
            if (red_light == 1) {
                printf("Red light on.\n");
                sleep(red_light);
                red_light = 0;
            } else if (yellow_light == 1) {
                printf("Yellow light on.\n");
                sleep(yellow_light);
                yellow_light = 0;
            } else if (green_light == 1) {
                printf("Green light on.\n");
                sleep(green_light);
                green_light = 0;
            }
        }
    } else {
        // Parent process
        printf("Parent process started.\n");
        printf("Waiting for child process to finish...\n");
        wait(NULL);
        printf("Child process finished.\n");
    }

    return 0;
}