//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10
#define LIGHT_ON "on"
#define LIGHT_OFF "off"

typedef struct {
    char name[30];
    char state[4]; // Can be "on" or "off"
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

// Function to create a new smart light
void createLight(const char *name) {
    if (light_count < MAX_LIGHTS) {
        strcpy(lights[light_count].name, name);
        strcpy(lights[light_count].state, LIGHT_OFF);
        light_count++;
    } else {
        printf("Too many lights! Cannot create more.\n");
    }
}

// Function to set the state of a light
void setLightState(const char *name, const char *state) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            strcpy(lights[i].state, state);
            printf("The light named '%s' is now %s.\n", name, state);
            return;
        }
    }
    printf("No light named '%s' found.\n", name);
}

// Function to display all lights and their states
void displayLights() {
    if (light_count == 0) {
        printf("Ah, the shadows linger. No lights registered.\n");
        return;
    }

    printf("\nIn this romantic abode, your lights are:\n");
    for (int i = 0; i < light_count; i++) {
        printf("Light: %s, State: %s\n", lights[i].name, lights[i].state);
    }
}

// Generate a charming ambiance with light dimming
void romanticDimming() {
    printf("A soft glow illuminates the room...\n");
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].state, LIGHT_ON) == 0) {
            printf("Dimming the light of '%s'... Inhale the ambiance!\n", lights[i].name);
            // Simulate a dimming effect by outputting dots
            for (int j = 0; j < 5; j++) {
                printf(".");
                fflush(stdout);
                sleep(1); // Sleep 1 second to mimic dimming
            }
            printf("The light of '%s' is softly dimmed.\n", lights[i].name);
        }
    }
}

// A function to welcome the user
void welcome() {
    printf("Welcome to the realm of soft lights and sweet whispers.\n");
    printf("Here, every light has a soul and every shadow a secret.\n");
}

int main() {
    welcome();

    // Creating some lights for the romantic ambiance
    createLight("Love Light");
    createLight("Candle Glow");
    createLight("Moonlight");
    
    // Displaying initial states
    displayLights();

    // Romantic command scenario
    char command[50];
    
    while (1) {
        printf("\nWhat would you like to whisper to the lights? ('exit' to leave)\n");
        fgets(command, sizeof(command), stdin);
        
        // Trim newline character from input
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("As the night draws to a close, farewell... until the lights call again.\n");
            break;
        } else if (strcmp(command, "Illuminate Love Light") == 0) {
            setLightState("Love Light", LIGHT_ON);
        } else if (strcmp(command, "Dim the lights") == 0) {
            romanticDimming();
        } else if (strcmp(command, "Shadows Dance") == 0) {
            printf("The lights flicker and all dances in shadows...\n");
        } else {
            printf("Ah, such a mysterious command, my love. Try again...\n");
        }
        
        // Display state after commands
        displayLights();
    }
    
    return 0;
}