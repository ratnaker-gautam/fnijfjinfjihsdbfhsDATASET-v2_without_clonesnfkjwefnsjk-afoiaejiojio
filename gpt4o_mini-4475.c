//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void display_instructions() {
    printf("Cyberpunk Neon Browser Plugin\n");
    printf("Toggle Neon Mode for a vibrant experience!\n");
    printf("Usage:\n");
    printf("1. Type 'toggle' to enable or disable Neon Mode.\n");
    printf("2. Type 'exit' to quit the plugin.\n");
}

void neon_mode_on() {
    printf("Neon Mode Activated!\n");
    printf("Setting background and text for a Cyberpunk aesthetic...\n");
    printf(
        "<style>\n"
        "body {\n"
        "    background-color: black;\n"
        "    color: lime;\n"
        "}\n"
        "a {\n"
        "    color: cyan;\n"
        "}\n"
        "h1, h2, h3, h4, h5 {\n"
        "    text-shadow: 0 0 5px magenta, 0 0 10px blue;\n"
        "}\n"
        "</style>\n"
    );
}

void neon_mode_off() {
    printf("Neon Mode Deactivated!\n");
    printf("Restoring normal browser appearance...\n");
    printf(
        "<style>\n"
        "body {\n"
        "    background-color: white;\n"
        "    color: black;\n"
        "}\n"
        "a {\n"
        "    color: blue;\n"
        "}\n"
        "</style>\n"
    );
}

int main() {
    char command[BUFFER_SIZE];
    int neon_active = 0;

    printf("Welcome to the Cyberpunk Neon Plugin!\n");
    display_instructions();

    while (1) {
        printf("> ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character from input

        if (strcmp(command, "toggle") == 0) {
            if (neon_active) {
                neon_mode_off();
                neon_active = 0;
            } else {
                neon_mode_on();
                neon_active = 1;
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Cyberpunk Neon Plugin...\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}