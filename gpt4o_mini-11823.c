//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_ROOMS 5
#define MAX_LIGHTS_PER_ROOM 3

typedef struct {
    char room_name[20];
    char lights[MAX_LIGHTS_PER_ROOM][20];
    int light_status[MAX_LIGHTS_PER_ROOM]; // 1 for ON, 0 for OFF
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_rooms() {
    strcpy(rooms[0].room_name, "Living Room");
    strcpy(rooms[0].lights[0], "Ceiling Light");
    strcpy(rooms[0].lights[1], "Lamp");
    strcpy(rooms[0].lights[2], "Wall Sconce");
    rooms[0].light_status[0] = 0;
    rooms[0].light_status[1] = 0;
    rooms[0].light_status[2] = 0;
    
    strcpy(rooms[1].room_name, "Bedroom");
    strcpy(rooms[1].lights[0], "Main Light");
    strcpy(rooms[1].lights[1], "Nightstand Lamp");
    strcpy(rooms[1].lights[2], "Closet Light");
    rooms[1].light_status[0] = 0;
    rooms[1].light_status[1] = 0;
    rooms[1].light_status[2] = 0;

    strcpy(rooms[2].room_name, "Kitchen");
    strcpy(rooms[2].lights[0], "Overhead Light");
    strcpy(rooms[2].lights[1], "Counter Lights");
    strcpy(rooms[2].lights[2], "Refrigerator Light");
    rooms[2].light_status[0] = 0;
    rooms[2].light_status[1] = 0;
    rooms[2].light_status[2] = 0;

    room_count = 3; // Total rooms initialized
}

void print_status() {
    printf("\nCurrent Light Status:\n");
    for (int i = 0; i < room_count; i++) {
        printf("%s:\n", rooms[i].room_name);
        for (int j = 0; j < MAX_LIGHTS_PER_ROOM; j++) {
            if (strcmp(rooms[i].lights[j], "") != 0) {
                printf("  - %s: %s\n", rooms[i].lights[j], 
                       rooms[i].light_status[j] ? "ON" : "OFF");
            }
        }
    }
}

void toggle_light(const char *room_name, const char *light_name) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].room_name, room_name) == 0) {
            for (int j = 0; j < MAX_LIGHTS_PER_ROOM; j++) {
                if (strcmp(rooms[i].lights[j], light_name) == 0) {
                    rooms[i].light_status[j] = !rooms[i].light_status[j];
                    printf("Toggled %s in %s. It's now %s!\n", light_name,
                           room_name, rooms[i].light_status[j] ? "ON" : "OFF");
                    return;
                }
            }
        }
    }
    printf("Oops! The light \"%s\" doesn't exist in room \"%s\"!\n", light_name, room_name);
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    char room_name[20];
    char light_name[20];
    
    initialize_rooms();

    printf("Welcome to the Smart Light Control System!\n");
    printf("Use the format 'turn on|off <light_name> in <room_name>' or 'status' to check the light status.\n");
    
    while (1) {
        printf("\nEnter your command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "status") == 0) {
            print_status();
        }
        else if (sscanf(command, "turn on %s in %[^\n]", light_name, room_name) == 2) {
            toggle_light(room_name, light_name);
        }
        else if (sscanf(command, "turn off %s in %[^\n]", light_name, room_name) == 2) {
            toggle_light(room_name, light_name);
        }
        else {
            printf("Oops! Unrecognized command! Please try again.\n");
        }
    }

    return 0;
}