//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    bool is_on;
} Light;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Light lights[MAX_ROOMS];
    int light_count;
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].light_count = 0;
    }
}

bool add_room(const char* room_name) {
    if (room_count >= MAX_ROOMS) {
        printf("Maximum room limit reached.\n");
        return false;
    }
    strncpy(rooms[room_count].name, room_name, MAX_NAME_LENGTH);
    room_count++;
    return true;
}

bool add_light_to_room(const char* room_name, const char* light_name) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            if (rooms[i].light_count >= MAX_ROOMS) {
                printf("Maximum light limit reached in room %s.\n", room_name);
                return false;
            }
            strncpy(rooms[i].lights[rooms[i].light_count].name, light_name, MAX_NAME_LENGTH);
            rooms[i].lights[rooms[i].light_count].is_on = false;
            rooms[i].light_count++;
            return true;
        }
    }
    printf("Room %s does not exist.\n", room_name);
    return false;
}

void toggle_light(const char* room_name, const char* light_name) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            for (int j = 0; j < rooms[i].light_count; j++) {
                if (strcmp(rooms[i].lights[j].name, light_name) == 0) {
                    rooms[i].lights[j].is_on = !rooms[i].lights[j].is_on;
                    printf("The light '%s' in room '%s' is now %s.\n", 
                           light_name, room_name, rooms[i].lights[j].is_on ? "ON" : "OFF");
                    return;
                }
            }
            printf("Light %s does not exist in room %s.\n", light_name, room_name);
            return;
        }
    }
    printf("Room %s does not exist.\n", room_name);
}

void list_lights(const char* room_name) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            printf("Lights in room %s:\n", room_name);
            for (int j = 0; j < rooms[i].light_count; j++) {
                printf("- %s: %s\n", rooms[i].lights[j].name, 
                       rooms[i].lights[j].is_on ? "ON" : "OFF");
            }
            return;
        }
    }
    printf("Room %s does not exist.\n", room_name);
}

void show_rooms() {
    printf("Available rooms:\n");
    for (int i = 0; i < room_count; i++) {
        printf("- %s\n", rooms[i].name);
    }
}

void show_menu() {
    printf("\nSmart Home Light Control System\n");
    printf("1. Add Room\n");
    printf("2. Add Light to Room\n");
    printf("3. Toggle Light\n");
    printf("4. List Lights in Room\n");
    printf("5. Show All Rooms\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

int main() {
    initialize_rooms();
    int choice;
    char room_name[MAX_NAME_LENGTH];
    char light_name[MAX_NAME_LENGTH];
    
    while (true) {
        show_menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter room name: ");
                scanf("%s", room_name);
                add_room(room_name);
                break;
            case 2:
                printf("Enter room name: ");
                scanf("%s", room_name);
                printf("Enter light name: ");
                scanf("%s", light_name);
                add_light_to_room(room_name, light_name);
                break;
            case 3:
                printf("Enter room name: ");
                scanf("%s", room_name);
                printf("Enter light name: ");
                scanf("%s", light_name);
                toggle_light(room_name, light_name);
                break;
            case 4:
                printf("Enter room name: ");
                scanf("%s", room_name);
                list_lights(room_name);
                break;
            case 5:
                show_rooms();
                break;
            case 6:
                printf("Exiting the system. Have a nice day!\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
        sleep(2); // Pause for a bit before the next action
    }
    
    return 0;
}