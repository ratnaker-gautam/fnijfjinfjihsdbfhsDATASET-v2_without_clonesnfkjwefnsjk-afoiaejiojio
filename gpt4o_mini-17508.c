//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define a structure for a smart light
typedef struct {
    char name[50];
    int brightness;  // 0 to 100
    int is_on;       // 0 for off, 1 for on
} SmartLight;

// Function prototypes
void initializeLight(SmartLight *light, const char *name);
void toggleLight(SmartLight *light);
void setBrightness(SmartLight *light, int level);
void displayLightStatus(const SmartLight *light);
void listCommands();

int main() {
    SmartLight livingRoomLight;
    initializeLight(&livingRoomLight, "Living Room Light");
    
    char command[50];
    int brightnessLevel;

    printf("Welcome to the Future Smart Home Control System!\n");
    printf("You can control your lights with voice commands.\n");
    printf("Type 'help' for a list of commands.\n");

    while (1) {
        printf("\nCommand: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(command, "help") == 0) {
            listCommands();
        } else if (strcmp(command, "toggle") == 0) {
            toggleLight(&livingRoomLight);
        } else if (sscanf(command, "set brightness %d", &brightnessLevel) == 1) {
            if (brightnessLevel >= 0 && brightnessLevel <= 100) {
                setBrightness(&livingRoomLight, brightnessLevel);
            } else {
                printf("Please enter a brightness level between 0 and 100.\n");
            }
        } else if (strcmp(command, "status") == 0) {
            displayLightStatus(&livingRoomLight);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home System. Goodbye!\n");
            break;
        } else {
            printf("Unrecognized command. Try again or type 'help'.\n");
        }
    }

    return 0;
}

void initializeLight(SmartLight *light, const char *name) {
    strcpy(light->name, name);
    light->brightness = 0;
    light->is_on = 0;
    printf("%s initialized.\n", light->name);
}

void toggleLight(SmartLight *light) {
    light->is_on = !light->is_on;
    printf("%s is now %s.\n", light->name, light->is_on ? "ON" : "OFF");
}

void setBrightness(SmartLight *light, int level) {
    light->brightness = level;
    if (light->is_on) {
        printf("The brightness of %s is set to %d%%.\n", light->name, light->brightness);
    } else {
        printf("%s is off. Turn it on to see the brightness.\n", light->name);
    }
}

void displayLightStatus(const SmartLight *light) {
    printf("Status of %s:\n", light->name);
    printf("  Power: %s\n", light->is_on ? "ON" : "OFF");
    printf("  Brightness: %d%%\n", light->brightness);
}

void listCommands() {
    printf("Available commands:\n");
    printf("  help              : Show this help message\n");
    printf("  toggle            : Turn the light on/off\n");
    printf("  set brightness X  : Set brightness level between 0-100\n");
    printf("  status            : Display current status of the light\n");
    printf("  exit              : Exit the system\n");
}