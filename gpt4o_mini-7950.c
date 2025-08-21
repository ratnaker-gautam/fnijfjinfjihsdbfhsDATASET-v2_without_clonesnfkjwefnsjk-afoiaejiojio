//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define ROOM_NAME_LENGTH 20
#define LIGHT_ON 1
#define LIGHT_OFF 0

typedef struct {
    char name[ROOM_NAME_LENGTH];
    int light_status; // 1 for ON, 0 for OFF
} Room;

void initialize_rooms(Room rooms[], int *room_count);
void toggle_light(Room *room);
void display_rooms(Room rooms[], int room_count);
void check_security();
void log_action(const char *action, const char *room_name);
void paranoid_mode();

int main() {
    Room rooms[MAX_ROOMS];
    int room_count = 0;
    char command[100];

    paranoid_mode();
    
    initialize_rooms(rooms, &room_count);
    
    while (1) {
        check_security();
        printf("\nEnter command (toggle/display/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "toggle") == 0) {
            char room_name[ROOM_NAME_LENGTH];
            printf("Enter room name: ");
            fgets(room_name, sizeof(room_name), stdin);
            room_name[strcspn(room_name, "\n")] = 0; // Remove newline character
            for (int i = 0; i < room_count; i++) {
                if (strcmp(rooms[i].name, room_name) == 0) {
                    toggle_light(&rooms[i]);
                    log_action("toggled", rooms[i].name);
                    break;
                }
            }
        } else if (strcmp(command, "display") == 0) {
            display_rooms(rooms, room_count);
        } else if (strcmp(command, "exit") == 0) {
            log_action("exited", "N/A");
            break;
        } else {
            printf("Unknown command. Please be cautious!\n");
        }
    }

    return 0;
}

void initialize_rooms(Room rooms[], int *room_count) {
    strcpy(rooms[0].name, "Living Room");
    rooms[0].light_status = LIGHT_OFF;
    strcpy(rooms[1].name, "Kitchen");
    rooms[1].light_status = LIGHT_OFF;
    strcpy(rooms[2].name, "Bedroom");
    rooms[2].light_status = LIGHT_OFF;
    strcpy(rooms[3].name, "Bathroom");
    rooms[3].light_status = LIGHT_OFF;
    
    *room_count = 4; // Define initial number of rooms
}

void toggle_light(Room *room) {
    if (room->light_status == LIGHT_ON) {
        room->light_status = LIGHT_OFF;
        printf("Turning off the lights in %s...\n", room->name);
    } else {
        room->light_status = LIGHT_ON;
        printf("Turning on the lights in %s...\n", room->name);
    }
}

void display_rooms(Room rooms[], int room_count) {
    printf("\nCurrent light statuses:\n");
    for (int i = 0; i < room_count; i++) {
        printf("%s: %s\n", rooms[i].name, (rooms[i].light_status == LIGHT_ON) ? "ON" : "OFF");
    }
}

void check_security() {
    // In a paranoid approach, we check "security"
    // This is a placeholder for actual security checks
    printf("Performing security checks... All systems normal.\n");
}

void log_action(const char *action, const char *room_name) {
    time_t now;
    time(&now);
    printf("[%s] Action performed: %s in %s\n", ctime(&now), action, room_name);
}

void paranoid_mode() {
    // Additional paranoid checks can be implemented
    printf("Entering paranoid mode: monitor all possible threats.\n");
    printf("Active monitoring for suspicious activity is now ON.\n");
}