//Code Llama-13B DATASET v1.0 Category: Smart home light control ; Style: invasive
// Smart home light control example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define NUM_LIGHTS 3
#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    int id;
    int state;
} Light;

Light lights[NUM_LIGHTS] = {
    {1, LIGHT_OFF},
    {2, LIGHT_OFF},
    {3, LIGHT_OFF}
};

void set_light_state(int id, int state) {
    if (id < 1 || id > NUM_LIGHTS) {
        printf("Invalid light ID\n");
        return;
    }

    lights[id - 1].state = state;
}

void print_light_state(int id) {
    if (id < 1 || id > NUM_LIGHTS) {
        printf("Invalid light ID\n");
        return;
    }

    if (lights[id - 1].state == LIGHT_ON) {
        printf("Light %d is on\n", id);
    } else {
        printf("Light %d is off\n", id);
    }
}

int main() {
    set_light_state(1, LIGHT_ON);
    set_light_state(2, LIGHT_ON);
    set_light_state(3, LIGHT_ON);

    print_light_state(1);
    print_light_state(2);
    print_light_state(3);

    set_light_state(1, LIGHT_OFF);
    set_light_state(2, LIGHT_OFF);
    set_light_state(3, LIGHT_OFF);

    print_light_state(1);
    print_light_state(2);
    print_light_state(3);

    return 0;
}