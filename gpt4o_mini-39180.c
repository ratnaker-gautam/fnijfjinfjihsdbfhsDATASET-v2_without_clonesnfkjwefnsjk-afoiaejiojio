//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[30];
    int state; // 0: off, 1: on
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void addLight(const char *name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, 30);
        lights[light_count].state = 0; 
        light_count++;
        printf("Light \"%s\" added successfully.\n", name);
    } else {
        printf("Cannot add more lights. Maximum limit reached!\n");
    }
}

void toggleLight(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = !lights[i].state;
            printf("Light \"%s\" is now %s.\n", name, lights[i].state ? "on" : "off");
            return;
        }
    }
    printf("Light \"%s\" not found!\n", name);
}

void checkLightStatus(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            printf("Light \"%s\" is currently %s.\n", name, lights[i].state ? "on" : "off");
            return;
        }
    }
    printf("Light \"%s\" not found!\n", name);
}

void listLights() {
    if (light_count == 0) {
        printf("No lights added yet!\n");
        return;
    }
    printf("Current lights in the system:\n");
    for (int i = 0; i < light_count; i++) {
        printf(" - %s: %s\n", lights[i].name, lights[i].state ? "on" : "off");
    }
}

void displayMenu() {
    printf("\nSmart Home Light Control System\n");
    printf("1. Add a Light\n");
    printf("2. Toggle Light\n");
    printf("3. Check Light Status\n");
    printf("4. List All Lights\n");
    printf("5. Exit\n");
}

int main() {
    char input[50];
    int choice;

    printf("Welcome to the Smart Home Light Control System!\n");

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        
        if (fgets(input, sizeof(input), stdin) != NULL) {
            choice = atoi(input);
            switch (choice) {
                case 1:
                    printf("Enter light name: ");
                    if (fgets(input, sizeof(input), stdin) != NULL) {
                        input[strcspn(input, "\n")] = 0; // Remove newline character
                        addLight(input);
                    }
                    break;
                case 2:
                    printf("Enter light name to toggle: ");
                    if (fgets(input, sizeof(input), stdin) != NULL) {
                        input[strcspn(input, "\n")] = 0;
                        toggleLight(input);
                    }
                    break;
                case 3:
                    printf("Enter light name to check status: ");
                    if (fgets(input, sizeof(input), stdin) != NULL) {
                        input[strcspn(input, "\n")] = 0;
                        checkLightStatus(input);
                    }
                    break;
                case 4:
                    listLights();
                    break;
                case 5:
                    printf("Exiting Smart Home Light Control System.\n");
                    exit(0);
                default:
                    printf("Invalid choice! Please try again.\n");
            }
        }
    }
    return 0;
}