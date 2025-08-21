//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 50
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int brightness; // 0-100
    int is_on; // 0 for off, 1 for on
} Light;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Light lights[MAX_ROOMS];
    int light_count;
} Room;

void initializeRoom(Room *room, const char *name) {
    strncpy(room->name, name, MAX_NAME_LENGTH);
    room->light_count = 0;
}

void addLightToRoom(Room *room, const char *light_name) {
    if (room->light_count >= MAX_ROOMS) {
        printf("Cannot add more lights to %s. Maximum limit reached.\n", room->name);
        return;
    }
    Light *new_light = &room->lights[room->light_count++];
    strncpy(new_light->name, light_name, MAX_NAME_LENGTH);
    new_light->brightness = 0;
    new_light->is_on = 0;
    printf("Added light %s to %s.\n", light_name, room->name);
}

void toggleLight(Light *light) {
    light->is_on = !light->is_on;
    printf("Light %s is now turned %s.\n", light->name, light->is_on ? "ON" : "OFF");
}

void setBrightness(Light *light, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Invalid brightness value for %s. Must be between 0 and 100.\n", light->name);
        return;
    }
    light->brightness = brightness;
    printf("Light %s brightness set to %d.\n", light->name, brightness);
}

void printRoomLights(const Room *room) {
    printf("Lights in %s:\n", room->name);
    for (int i = 0; i < room->light_count; i++) {
        Light *light = &room->lights[i];
        printf("  - %s: %s (Brightness: %d%%)\n", light->name, 
                light->is_on ? "ON" : "OFF", 
                light->brightness);
    }
}

void parseCommand(char *command, Room *rooms, int room_count) {
    char room_name[MAX_NAME_LENGTH];
    char action[MAX_NAME_LENGTH];
    char light_name[MAX_NAME_LENGTH];
    int brightness;

    if (sscanf(command, "%s %s %s %d", room_name, action, light_name, &brightness) >= 3) {
        // Command for a specific light
        for (int i = 0; i < room_count; i++) {
            if (strcmp(rooms[i].name, room_name) == 0) {
                for (int j = 0; j < rooms[i].light_count; j++) {
                    Light *light = &rooms[i].lights[j];
                    if (strcmp(light->name, light_name) == 0) {
                        if (strcmp(action, "toggle") == 0) {
                            toggleLight(light);
                        } else if (strcmp(action, "brightness") == 0) {
                            setBrightness(light, brightness);
                        }
                        return;
                    }
                }
                printf("Light %s not found in room %s.\n", light_name, room_name);
                return;
            }
        }
        printf("Room %s not found.\n", room_name);
    } else {
        printf("Invalid command format. Use: <room_name> <action> <light_name> [<brightness>]\n");
    }
}

void printHelp() {
    printf("Smart Home Light Control - Commands:\n");
    printf("  <room_name> toggle <light_name> - Toggles the specified light.\n");
    printf("  <room_name> brightness <light_name> <brightness_value> - Sets brightness.\n");
    printf("  help - Displays this help message.\n");
    printf("  exit - Exits the program.\n");
}

int main() {
    Room rooms[2];
    initializeRoom(&rooms[0], "LivingRoom");
    addLightToRoom(&rooms[0], "MainLight");
    addLightToRoom(&rooms[0], "AccentLight");
    
    initializeRoom(&rooms[1], "Bedroom");
    addLightToRoom(&rooms[1], "ReadingLight");

    char command[MAX_COMMAND_LENGTH];
    
    printf("Welcome to the Smart Home Light Control System!\n");
    printHelp();

    while (1) {
        printf("\nEnter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "help") == 0) {
            printHelp();
        } else {
            parseCommand(command, rooms, 2);
        }

        for (int i = 0; i < 2; i++) {
            printRoomLights(&rooms[i]);
        }
    }

    printf("Exiting Smart Home Light Control System. Goodbye!\n");
    return 0;
}