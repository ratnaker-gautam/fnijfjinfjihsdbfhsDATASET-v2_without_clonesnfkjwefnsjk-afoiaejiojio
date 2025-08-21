//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 4
#define LIGHT_ON 1
#define LIGHT_OFF 0

int light_states[NUM_LIGHTS] = {LIGHT_OFF, LIGHT_OFF, LIGHT_OFF, LIGHT_OFF};
char* light_names[NUM_LIGHTS] = {"Living Room", "Kitchen", "Bedroom", "Bathroom"};

void turn_on_light(int light_index) {
    light_states[light_index] = LIGHT_ON;
    printf("%s is now on.\n", light_names[light_index]);
}

void turn_off_light(int light_index) {
    light_states[light_index] = LIGHT_OFF;
    printf("%s is now off.\n", light_names[light_index]);
}

void toggle_light(int light_index) {
    if (light_states[light_index] == LIGHT_ON) {
        turn_off_light(light_index);
    } else {
        turn_on_light(light_index);
    }
}

void print_light_status() {
    printf("Current light status:\n");
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (light_states[i] == LIGHT_ON) {
            printf("%s is on.\n", light_names[i]);
        } else {
            printf("%s is off.\n", light_names[i]);
        }
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        int choice = rand() % 4;
        printf("You randomly chose to control the %s.\n", light_names[choice]);

        int action = rand() % 3;
        if (action == 0) {
            turn_on_light(choice);
        } else if (action == 1) {
            turn_off_light(choice);
        } else {
            toggle_light(choice);
        }

        print_light_status();

        sleep(1);
    }

    return 0;
}