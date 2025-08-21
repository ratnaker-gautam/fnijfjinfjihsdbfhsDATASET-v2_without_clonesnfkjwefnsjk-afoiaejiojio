//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main() {
    printf("\n\033[31m=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|==========================================|\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m| Welcome to the Post-Apocalyptic Traffic Light Controller! |\033[0m\n");
    printf("\033[31m|==========================================|\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|                                         |\033[0m\n");
    printf("\033[31m|==========================================|\033[0m\n");
    printf("\n");

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Set the initial state of the traffic light
    int state = 1; // 1 = green, 2 = yellow, 3 = red

    // Main loop
    while (1) {
        // Change the state of the traffic light
        switch (state) {
            case 1: // Green
                printf("\033[32m|                                         |\033[0m\n");
                printf("\033[32m|                                         |\033[0m\n");
                printf("\033[32m|                GREEN LIGHT                |\033[0m\n");
                printf("\033[32m|                                         |\033[0m\n");
                printf("\033[32m|                                         |\033[0m\n");
                state = 2; // Yellow next
                break;
            case 2: // Yellow
                printf("\033[33m|                                         |\033[0m\n");
                printf("\033[33m|                                         |\033[0m\n");
                printf("\033[33m|                YELLOW LIGHT                |\033[0m\n");
                printf("\033[33m|                                         |\033[0m\n");
                printf("\033[33m|                                         |\033[0m\n");
                state = 3; // Red next
                break;
            case 3: // Red
                printf("\033[31m|                                         |\033[0m\n");
                printf("\033[31m|                                         |\033[0m\n");
                printf("\033[31m|                RED LIGHT                |\033[0m\n");
                printf("\033[31m|                                         |\033[0m\n");
                printf("\033[31m|                                         |\033[0m\n");
                state = 1; // Green next
                break;
        }

        // Wait for a random amount of time
        sleep(rand() % 10 + 1);
    }

    return 0;
}