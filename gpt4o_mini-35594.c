//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int is_on;
} Room;

void initialize_rooms(Room* rooms, int* room_count) {
    *room_count = 0;
    // Sample rooms
    strcpy(rooms[*room_count].name, "Living Room");
    rooms[*room_count].is_on = 0;
    (*room_count)++;
    
    strcpy(rooms[*room_count].name, "Bedroom");
    rooms[*room_count].is_on = 0;
    (*room_count)++;

    strcpy(rooms[*room_count].name, "Kitchen");
    rooms[*room_count].is_on = 0;
    (*room_count)++;

    strcpy(rooms[*room_count].name, "Bathroom");
    rooms[*room_count].is_on = 0;
    (*room_count)++;

    strcpy(rooms[*room_count].name, "Hallway");
    rooms[*room_count].is_on = 0;
    (*room_count)++;
}

void toggle_light(Room* rooms, int room_count, const char* room_name) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            rooms[i].is_on = !rooms[i].is_on;
            printf("The light in the %s is now %s.\n", rooms[i].name, rooms[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Room %s not found.\n", room_name);
}

void show_status(const Room* rooms, int room_count) {
    printf("\nRoom Light Status:\n");
    for (int i = 0; i < room_count; i++) {
        printf("  %s: %s\n", rooms[i].name, rooms[i].is_on ? "ON" : "OFF");
    }
    printf("\n");
}

int main() {
    Room rooms[MAX_ROOMS];
    int room_count = 0;

    initialize_rooms(rooms, &room_count);

    char command[100];
    char room_name[MAX_NAME_LENGTH];

    printf("Welcome to the Smart Home Light Control System!\n");
    printf("Commands: \n");
    printf("  toggle <room_name>\n");
    printf("  status\n");
    printf("  exit\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character
        command[strcspn(command, "\n")] = '\0'; 
        
        if (strncmp(command, "toggle", 6) == 0) {
            sscanf(command + 7, "%s", room_name);
            toggle_light(rooms, room_count, room_name);
        } else if (strcmp(command, "status") == 0) {
            show_status(rooms, room_count);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Light Control System. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}