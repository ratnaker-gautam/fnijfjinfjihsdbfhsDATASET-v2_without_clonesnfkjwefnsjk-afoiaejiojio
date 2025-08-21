//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3

// Function prototypes
void initialize(int *state);
void change_light(int *state);
void print_state(int state);

int main() {
    int state = GREEN;
    srand(time(NULL));

    initialize(&state);

    while(1) {
        change_light(&state);
        print_state(state);
        sleep(1);
    }

    return 0;
}

void initialize(int *state) {
    int random_state = rand() % 3;
    switch(random_state) {
        case 0:
            *state = GREEN;
            break;
        case 1:
            *state = YELLOW;
            break;
        case 2:
            *state = RED;
            break;
    }
}

void change_light(int *state) {
    int random_state = rand() % 3;
    switch(random_state) {
        case 0:
            if(*state == GREEN)
                *state = YELLOW;
            else if(*state == YELLOW)
                *state = RED;
            else if(*state == RED)
                *state = GREEN;
            break;
        case 1:
            if(*state == GREEN)
                *state = RED;
            else if(*state == YELLOW)
                *state = GREEN;
            else if(*state == RED)
                *state = YELLOW;
            break;
        case 2:
            if(*state == GREEN)
                *state = RED;
            else if(*state == YELLOW)
                *state = GREEN;
            else if(*state == RED)
                *state = YELLOW;
            break;
    }
}

void print_state(int state) {
    switch(state) {
        case GREEN:
            printf("The light is green.\n");
            break;
        case YELLOW:
            printf("The light is yellow.\n");
            break;
        case RED:
            printf("The light is red.\n");
            break;
    }
}