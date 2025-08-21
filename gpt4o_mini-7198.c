//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define COMMAND_BUFFER 100

typedef struct {
    int id;
    char name[20];
    int status; // 1 for ON, 0 for OFF
} Light;

Light lights[MAX_LIGHTS];
int lightCount = 0;

void initLights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        snprintf(lights[i].name, sizeof(lights[i].name), "Light%d", i + 1);
        lights[i].status = 0; // All lights initially OFF
    }
    lightCount = MAX_LIGHTS;
}

void addLight(char *name) {
    if (lightCount < MAX_LIGHTS) {
        lights[lightCount].id = lightCount;
        strncpy(lights[lightCount].name, name, sizeof(lights[lightCount].name) - 1);
        lights[lightCount].status = 0;
        lightCount++;
        printf("Added %s\n", name);
    } else {
        printf("Cannot add more lights. Maximum limit reached.\n");
    }
}

void toggleLight(int id) {
    if (id >= 0 && id < lightCount) {
        lights[id].status = !lights[id].status;
        printf("%s is now %s\n", lights[id].name, lights[id].status ? "ON" : "OFF");
    } else {
        printf("Light ID %d not found.\n", id);
    }
}

void listLights() {
    printf("Current Lights in the System:\n");
    for (int i = 0; i < lightCount; i++) {
        printf("ID: %d, Name: %s, Status: %s\n", 
               lights[i].id, 
               lights[i].name, 
               lights[i].status ? "ON" : "OFF");
    }
}

void printHelp() {
    printf("Commands:\n");
    printf("  list        - List all lights\n");
    printf("  toggle <id> - Toggle the light with the given ID\n");
    printf("  add <name>  - Add a new light with the given name\n");
    printf("  help        - Show this help message\n");
    printf("  exit        - Exit the program\n");
}

int main() {
    initLights();
    char command[COMMAND_BUFFER];
    
    printHelp();
    
    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break; // Break on EOF or error
        }

        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "list") == 0) {
            listLights();
        } else if (strncmp(command, "toggle ", 7) == 0) {
            int lightId = atoi(command + 7);
            toggleLight(lightId);
        } else if (strncmp(command, "add ", 4) == 0) {
            char *lightName = command + 4;
            addLight(lightName);
        } else if (strcmp(command, "help") == 0) {
            printHelp();
        } else {
            printf("Unknown command: %s\n", command);
            printHelp();
        }
    }

    printf("Exiting Smart Home Light Control.\n");

    return 0;
}