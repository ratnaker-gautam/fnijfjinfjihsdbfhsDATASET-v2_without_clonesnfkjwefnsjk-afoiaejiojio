//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

// Function prototypes
void change_light(int* current_light, int* next_light);
int get_next_light(int current_light);

int main() {
    int current_light = RED;
    int next_light = GREEN;
    int* lights[] = {&current_light, &next_light};

    srand(time(NULL));
    int random_light = rand() % 3;

    while(1) {
        change_light(lights, 2);
        printf("Current light: ");
        if(current_light == RED) {
            printf("RED\n");
        }
        else if(current_light == YELLOW) {
            printf("YELLOW\n");
        }
        else {
            printf("GREEN\n");
        }
        printf("Next light: ");
        if(next_light == RED) {
            printf("RED\n");
        }
        else if(next_light == YELLOW) {
            printf("YELLOW\n");
        }
        else {
            printf("GREEN\n");
        }
        printf("\n");

        if(random_light == RED) {
            printf("Emergency vehicle approaching, switching to red light.\n");
            current_light = RED;
            next_light = RED;
        }
        else if(random_light == YELLOW) {
            printf("Pedestrian crossing, switching to yellow light.\n");
            current_light = YELLOW;
            next_light = RED;
        }
        else {
            printf("No special conditions, continuing normal cycle.\n");
        }

        sleep(1);
    }

    return 0;
}

void change_light(int* current_light, int* next_light) {
    int temp = *current_light;
    *current_light = *next_light;
    *next_light = temp;
}

int get_next_light(int current_light) {
    if(current_light == RED) {
        return GREEN;
    }
    else if(current_light == GREEN) {
        return YELLOW;
    }
    else {
        return RED;
    }
}