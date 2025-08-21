//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_LIGHTS 10

struct light {
    int state; // 0 = off, 1 = on
    char *name;
};

struct smart_home {
    struct light lights[MAX_LIGHTS];
    int num_lights;
};

int main(int argc, char *argv[]) {
    // Create a new smart home instance
    struct smart_home home;

    // Initialize the lights
    home.num_lights = 0;
    for (int i = 0; i < MAX_LIGHTS; i++) {
        home.lights[i].state = 0;
        home.lights[i].name = NULL;
    }

    // Parse the command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            // Add a new light
            if (home.num_lights >= MAX_LIGHTS) {
                fprintf(stderr, "Error: Maximum number of lights reached\n");
                return EXIT_FAILURE;
            }

            home.lights[home.num_lights].name = argv[++i];
            home.lights[home.num_lights].state = 0;
            home.num_lights++;
        } else if (strcmp(argv[i], "-l") == 0) {
            // List the lights
            for (int j = 0; j < home.num_lights; j++) {
                printf("%s: %s\n", home.lights[j].name, home.lights[j].state ? "on" : "off");
            }
        } else if (strcmp(argv[i], "-t") == 0) {
            // Toggle a light
            char *name = argv[++i];

            for (int j = 0; j < home.num_lights; j++) {
                if (strcmp(home.lights[j].name, name) == 0) {
                    home.lights[j].state = !home.lights[j].state;
                    printf("%s: %s\n", name, home.lights[j].state ? "on" : "off");
                    break;
                }
            }
        }
    }

    return EXIT_SUCCESS;
}