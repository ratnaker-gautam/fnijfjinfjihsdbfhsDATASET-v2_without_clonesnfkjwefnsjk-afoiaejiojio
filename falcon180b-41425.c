//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

// Function prototypes
void initialize();
void display_lights();
void change_lights();
void pedestrian_button();

int main() {
    initialize();

    while (true) {
        system("clear");
        display_lights();
        change_lights();
        pedestrian_button();
        sleep(1);
    }

    return 0;
}

void initialize() {
    srand(time(0));
    int random = rand() % 3;
    if (random == 0) {
        printf("Initializing with red light...\n");
    } else if (random == 1) {
        printf("Initializing with yellow light...\n");
    } else {
        printf("Initializing with green light...\n");
    }
}

void display_lights() {
    printf("\n");
    printf(" _____ \n");
    printf("|     | %c\n", (char)RED + 'A');
    printf("|_____| %c\n", (char)GREEN + 'B');
    printf("\n");
}

void change_lights() {
    int current_light = rand() % 5;
    if (current_light == RED) {
        printf("Changing to yellow light...\n");
        system("clear");
        display_lights();
        sleep(1);
    } else if (current_light == YELLOW) {
        printf("Changing to green light...\n");
        system("clear");
        display_lights();
        sleep(1);
    } else if (current_light == GREEN) {
        printf("Changing to red light...\n");
        system("clear");
        display_lights();
        sleep(1);
    } else if (current_light == PEDESTRIAN_RED) {
        printf("Changing to pedestrian green light...\n");
        system("clear");
        display_lights();
        sleep(1);
    } else {
        printf("Changing to pedestrian red light...\n");
        system("clear");
        display_lights();
        sleep(1);
    }
}

void pedestrian_button() {
    int random = rand() % 2;
    if (random == 0) {
        printf("Pedestrian button pressed...\n");
        system("clear");
        display_lights();
        change_lights();
    }
}