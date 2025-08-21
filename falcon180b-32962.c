//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3
#define PEDESTRIAN 4

#define GREEN_TIME 10
#define YELLOW_TIME 5
#define RED_TIME 20
#define PEDESTRIAN_TIME 30

char* state_names[] = {"Green", "Yellow", "Red", "Pedestrian"};

void change_state(int* current_state, int new_state) {
    *current_state = new_state;
    printf("The traffic light is now in the %s state.\n", state_names[*current_state]);
}

void run_traffic_light() {
    int current_state = GREEN;
    int pedestrian_requested = 0;
    int pedestrian_timer = 0;

    while (1) {
        if (current_state == GREEN) {
            printf("The traffic light is green.\n");
            if (pedestrian_requested) {
                pedestrian_timer++;
                if (pedestrian_timer == PEDESTRIAN_TIME) {
                    change_state(&current_state, PEDESTRIAN);
                    pedestrian_timer = 0;
                }
            } else {
                if (rand() % 100 == 0) {
                    change_state(&current_state, YELLOW);
                }
            }
        } else if (current_state == YELLOW) {
            printf("The traffic light is yellow.\n");
            if (pedestrian_requested) {
                pedestrian_timer++;
                if (pedestrian_timer == PEDESTRIAN_TIME) {
                    change_state(&current_state, PEDESTRIAN);
                    pedestrian_timer = 0;
                }
            } else {
                if (rand() % 100 == 0) {
                    change_state(&current_state, RED);
                }
            }
        } else if (current_state == RED) {
            printf("The traffic light is red.\n");
            if (rand() % 100 == 0) {
                change_state(&current_state, GREEN);
            }
        } else if (current_state == PEDESTRIAN) {
            printf("The traffic light is in pedestrian mode.\n");
            if (rand() % 100 == 0) {
                change_state(&current_state, GREEN);
            }
        }

        if (current_state == GREEN || current_state == PEDESTRIAN) {
            pedestrian_requested = 0;
        }

        sleep(1);
    }
}

int main() {
    srand(time(NULL));
    run_traffic_light();

    return 0;
}