//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int brightness; // from 0 to 100
    int status; // 0 is off, 1 is on
} SmartLight;

SmartLight lights[MAX_DEVICES];
int lightCount = 0;

// Function prototypes
void addLight(const char *name);
void changeBrightness(const char *name, int brightness);
void toggleLight(const char *name);
void displayLights();
void init();

void init() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        snprintf(lights[i].name, MAX_NAME_LENGTH, "Light %d", i + 1);
        lights[i].brightness = 0;
        lights[i].status = 0;
    }
    lightCount = MAX_DEVICES;
}

void addLight(const char *name) {
    if (lightCount < MAX_DEVICES) {
        snprintf(lights[lightCount].name, MAX_NAME_LENGTH, "%s", name);
        lights[lightCount].brightness = 0;
        lights[lightCount].status = 0;
        lightCount++;
        printf("Added light: %s\n", name);
    } else {
        printf("Cannot add more lights. Maximum limit reached.\n");
    }
}

void changeBrightness(const char *name, int brightness) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].brightness = (brightness < 0) ? 0 : (brightness > 100) ? 100 : brightness;
            printf("Brightness of %s set to %d\n", lights[i].name, lights[i].brightness);
            return;
        }
    }
    printf("Light with name %s not found.\n", name);
}

void toggleLight(const char *name) {
    for (int i = 0; i < lightCount; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].status = !lights[i].status;
            printf("%s is now %s.\n", lights[i].name, lights[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Light with name %s not found.\n", name);
}

void displayLights() {
    printf("Current lights status:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("Name: %s, Status: %s, Brightness: %d%%\n",
               lights[i].name,
               lights[i].status ? "ON" : "OFF",
               lights[i].brightness);
    }
}

void executeCommand(char *command) {
    char action[10], name[MAX_NAME_LENGTH];
    int value;

    sscanf(command, "%s %s %d", action, name, &value);
    if (strcmp(action, "add") == 0) {
        addLight(name);
    } else if (strcmp(action, "brightness") == 0) {
        changeBrightness(name, value);
    } else if (strcmp(action, "toggle") == 0) {
        toggleLight(name);
    } else if (strcmp(action, "show") == 0) {
        displayLights();
    } else {
        printf("Unknown command: %s\n", action);
    }
}

int main() {
    init();
    char command[100];

    printf("Welcome to Smart Home Light Control!\n");
    printf("Commands: add <name>, brightness <name> <value>, toggle <name>, show, exit\n");
    
    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if (strcmp(command, "exit") == 0) {
            break;
        }
        executeCommand(command);
    }

    printf("Exiting Smart Home Light Control. Goodbye!\n");
    return 0;
}