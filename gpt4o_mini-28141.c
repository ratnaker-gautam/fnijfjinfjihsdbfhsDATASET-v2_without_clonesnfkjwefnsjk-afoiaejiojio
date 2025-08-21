//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROOMS 10

typedef struct {
    char name[20];
    bool light_on;
    float temperature;
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void add_room(const char *name) {
    if (room_count >= MAX_ROOMS) {
        printf("Maximum number of rooms reached.\n");
        return;
    }
    strcpy(rooms[room_count].name, name);
    rooms[room_count].light_on = false;
    rooms[room_count].temperature = 22.0; // Default temperature
    room_count++;
    printf("Room '%s' added.\n", name);
}

void toggle_light(const char *name) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].name, name) == 0) {
            rooms[i].light_on = !rooms[i].light_on;
            printf("Light in room '%s' is now %s.\n", name, rooms[i].light_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Room '%s' not found.\n", name);
}

void set_temperature(const char *name, float temperature) {
    for (int i = 0; i < room_count; i++) {
        if (strcmp(rooms[i].name, name) == 0) {
            rooms[i].temperature = temperature;
            printf("Temperature in room '%s' set to %.2f°C.\n", name, temperature);
            return;
        }
    }
    printf("Room '%s' not found.\n", name);
}

void display_status() {
    printf("\nCurrent Smart Home Status:\n");
    for (int i = 0; i < room_count; i++) {
        printf("Room: %s | Light: %s | Temperature: %.2f°C\n",
               rooms[i].name,
               rooms[i].light_on ? "ON" : "OFF",
               rooms[i].temperature);
    }
    printf("\n");
}

int main() {
    char command[256];
    char room_name[20];
    float temperature;

    printf("Welcome to the Smart Home Automation System!\n");
    
    while (true) {
        printf("Enter command (add, toggle, set_temp, status, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "add") == 0) {
            printf("Enter room name: ");
            fgets(room_name, sizeof(room_name), stdin);
            room_name[strcspn(room_name, "\n")] = 0; // Remove newline character
            add_room(room_name);
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter room name: ");
            fgets(room_name, sizeof(room_name), stdin);
            room_name[strcspn(room_name, "\n")] = 0; // Remove newline character
            toggle_light(room_name);
        } else if (strcmp(command, "set_temp") == 0) {
            printf("Enter room name: ");
            fgets(room_name, sizeof(room_name), stdin);
            room_name[strcspn(room_name, "\n")] = 0; // Remove newline character
            printf("Enter temperature: ");
            scanf("%f", &temperature);
            getchar(); // Consume the newline character left by scanf
            set_temperature(room_name, temperature);
        } else if (strcmp(command, "status") == 0) {
            display_status();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Smart Home Automation System. Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }
    
    return 0;
}