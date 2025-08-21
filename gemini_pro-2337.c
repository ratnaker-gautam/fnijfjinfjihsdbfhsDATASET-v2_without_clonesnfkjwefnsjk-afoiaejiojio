//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 16

int main() {
    // Create an array of lights.
    bool lights[MAX_LIGHTS];
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i] = false;
    }

    // Create a loop to get user input.
    while (true) {
        // Get the user's input.
        printf("Enter a command: ");
        char command[100];
        scanf("%s", command);

        // Parse the user's input.
        if (strcmp(command, "on") == 0) {
            // Turn on a light.
            printf("Which light do you want to turn on? ");
            int lightNumber;
            scanf("%d", &lightNumber);
            lights[lightNumber - 1] = true;
        } else if (strcmp(command, "off") == 0) {
            // Turn off a light.
            printf("Which light do you want to turn off? ");
            int lightNumber;
            scanf("%d", &lightNumber);
            lights[lightNumber - 1] = false;
        } else if (strcmp(command, "status") == 0) {
            // Get the status of all lights.
            for (int i = 0; i < MAX_LIGHTS; i++) {
                printf("Light %d is %s.\n", i + 1, lights[i] ? "on" : "off");
            }
        } else if (strcmp(command, "quit") == 0) {
            // Quit the program.
            break;
        } else {
            // Print an error message.
            printf("Invalid command.\n");
        }
    }

    return 0;
}