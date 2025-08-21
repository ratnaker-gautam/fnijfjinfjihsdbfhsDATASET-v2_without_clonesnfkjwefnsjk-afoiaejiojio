//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define RED     1
#define YELLOW  2
#define GREEN   3

typedef struct {
    int state;
    int duration;
} light_config_t;

static const light_config_t default_config[] = {
    { RED,     10 },
    { YELLOW,  5 },
    { GREEN,   15 },
};

int main(int argc, char *argv[])
{
    // Parse command-line arguments
    int num_lights = 3;
    int *lights = malloc(sizeof(int) * num_lights);
    if (lights == NULL) {
        printf("Error: malloc failed\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < num_lights; i++) {
        lights[i] = default_config[i].state;
    }

    // Run the traffic light controller
    while (1) {
        // Update the lights
        for (int i = 0; i < num_lights; i++) {
            if (lights[i] == RED) {
                lights[i] = YELLOW;
            } else if (lights[i] == YELLOW) {
                lights[i] = GREEN;
            } else if (lights[i] == GREEN) {
                lights[i] = RED;
            }
        }

        // Print the lights
        for (int i = 0; i < num_lights; i++) {
            printf("Light %d: %s\n", i, lights[i] == RED ? "RED" : lights[i] == YELLOW ? "YELLOW" : "GREEN");
        }

        // Sleep for 1 second
        sleep(1);
    }

    // Free the lights
    free(lights);

    return EXIT_SUCCESS;
}