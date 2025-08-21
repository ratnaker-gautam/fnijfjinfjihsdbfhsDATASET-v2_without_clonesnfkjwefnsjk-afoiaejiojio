//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 20

void light_switch(int light) {
    printf("The light is now %s\n", light == RED_LIGHT? "RED" : light == YELLOW_LIGHT? "YELLOW" : "GREEN");
}

int main() {
    int current_light = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;
    int next_light = GREEN_LIGHT;
    int pedestrian_count = 0;

    srand(time(NULL));

    while(1) {
        system("clear");
        printf("Current light: %s\n", current_light == RED_LIGHT? "RED" : current_light == YELLOW_LIGHT? "YELLOW" : "GREEN");
        printf("Duration left: %d seconds\n", duration);
        printf("Pedestrians waiting: %d\n", pedestrian_count);

        if(duration == 0) {
            light_switch(next_light);
            duration = next_light == RED_LIGHT? RED_LIGHT_DURATION : next_light == YELLOW_LIGHT? YELLOW_LIGHT_DURATION : GREEN_LIGHT_DURATION;
        }
        else {
            duration--;
        }

        if(current_light == RED_LIGHT && duration == 0) {
            if(pedestrian_count > 0) {
                light_switch(YELLOW_LIGHT);
                duration = YELLOW_LIGHT_DURATION;
            }
            else {
                light_switch(GREEN_LIGHT);
                duration = GREEN_LIGHT_DURATION;
            }
        }
        else if(current_light == YELLOW_LIGHT && duration == 0) {
            light_switch(RED_LIGHT);
            duration = RED_LIGHT_DURATION;
        }
        else if(current_light == GREEN_LIGHT && duration == 0) {
            light_switch(YELLOW_LIGHT);
            duration = YELLOW_LIGHT_DURATION;
        }

        if(current_light == RED_LIGHT) {
            printf("Press enter to add pedestrians waiting to cross...\n");
            getchar();
            pedestrian_count++;
        }
        else if(current_light == GREEN_LIGHT) {
            printf("Press enter to remove pedestrians waiting to cross...\n");
            getchar();
            pedestrian_count--;
        }

        if(pedestrian_count == 0 && current_light == RED_LIGHT) {
            light_switch(GREEN_LIGHT);
            duration = GREEN_LIGHT_DURATION;
        }

        sleep(1);
    }

    return 0;
}