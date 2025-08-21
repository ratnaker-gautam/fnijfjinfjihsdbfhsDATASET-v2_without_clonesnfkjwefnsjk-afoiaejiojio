//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int light_state = RED_LIGHT;
int duration_red = 20;
int duration_yellow = 5;
int duration_green = 30;

void change_light(int new_state) {
    light_state = new_state;
    printf("Light state changed to %d\n", light_state);
}

void timer() {
    int random_duration = rand() % 60;
    printf("Timer started with duration %d seconds\n", random_duration);
    sleep(random_duration);
    change_light(RED_LIGHT);
}

int main() {
    srand(time(NULL));
    while (1) {
        if (light_state == RED_LIGHT) {
            printf("Pedestrians crossing\n");
            sleep(duration_red);
            change_light(YELLOW_LIGHT);
        }
        else if (light_state == YELLOW_LIGHT) {
            printf("Get ready to cross\n");
            sleep(duration_yellow);
            change_light(GREEN_LIGHT);
        }
        else if (light_state == GREEN_LIGHT) {
            printf("Cars passing\n");
            sleep(duration_green);
            change_light(RED_LIGHT);
        }
        else {
            printf("Invalid light state\n");
            change_light(RED_LIGHT);
        }
        timer();
    }
    return 0;
}