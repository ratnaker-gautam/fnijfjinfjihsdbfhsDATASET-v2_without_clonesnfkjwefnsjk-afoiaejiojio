//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
    int current_light = RED;
    int duration_red = 10;
    int duration_yellow = 3;
    int duration_green = 15;
    int total_duration = duration_red + duration_yellow + duration_green;
    int current_time = 0;

    printf("Welcome to the city of Verona!\n");
    printf("Our traffic lights are controlled by the love story of Romeo and Juliet.\n");
    printf("Red light represents the Montagues, yellow light represents the Capulets,\n");
    printf("and green light represents the love between Romeo and Juliet.\n");
    printf("The duration of each light is as follows:\n");
    printf("- Red light: %d seconds\n", duration_red);
    printf("- Yellow light: %d seconds\n", duration_yellow);
    printf("- Green light: %d seconds\n", duration_green);
    printf("Total duration: %d seconds\n", total_duration);

    while (current_time < total_duration) {
        switch (current_light) {
            case RED:
                printf("The Montagues are in power. The traffic light is red.\n");
                current_time += duration_red;
                break;
            case YELLOW:
                printf("The Capulets are gaining power. The traffic light is yellow.\n");
                current_time += duration_yellow;
                break;
            case GREEN:
                printf("Romeo and Juliet's love is strong. The traffic light is green.\n");
                current_time += duration_green;
                break;
            default:
                printf("Error: Invalid traffic light color.\n");
                exit(1);
        }
        current_light++;
        if (current_light > GREEN) {
            current_light = RED;
        }
    }

    printf("The traffic light cycle has ended. Thank you for visiting Verona!\n");

    return 0;
}