//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int is_on;
    int brightness; // 0 (off) to 100 (full brightness)
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int room_count;
} SmartHome;

void initialize_home(SmartHome *home) {
    home->room_count = 0;
}

void add_room(SmartHome *home, const char *name) {
    if (home->room_count < MAX_ROOMS) {
        strncpy(home->rooms[home->room_count].name, name, MAX_NAME_LENGTH);
        home->rooms[home->room_count].is_on = 0; // initially off
        home->rooms[home->room_count].brightness = 0; // initially off
        home->room_count++;
    } else {
        printf("Cannot add more rooms, limit reached!\n");
    }
}

void turn_on_light(SmartHome *home, const char *room_name) {
    for (int i = 0; i < home->room_count; i++) {
        if (strcmp(home->rooms[i].name, room_name) == 0) {
            home->rooms[i].is_on = 1;
            home->rooms[i].brightness = 100; // Default to full brightness
            printf("Light in %s is turned ON.\n", room_name);
            return;
        }
    }
    printf("Room %s not found.\n", room_name);
}

void turn_off_light(SmartHome *home, const char *room_name) {
    for (int i = 0; i < home->room_count; i++) {
        if (strcmp(home->rooms[i].name, room_name) == 0) {
            home->rooms[i].is_on = 0;
            home->rooms[i].brightness = 0; // Turn off light
            printf("Light in %s is turned OFF.\n", room_name);
            return;
        }
    }
    printf("Room %s not found.\n", room_name);
}

void adjust_brightness(SmartHome *home, const char *room_name, int brightness) {
    if (brightness < 0 || brightness > 100) {
        printf("Brightness value must be between 0 and 100.\n");
        return;
    }
    
    for (int i = 0; i < home->room_count; i++) {
        if (strcmp(home->rooms[i].name, room_name) == 0) {
            home->rooms[i].brightness = brightness;
            if (brightness > 0) {
                home->rooms[i].is_on = 1; // Turn on light if brightness is set
            }
            printf("Brightness in %s set to %d%%.\n", room_name, brightness);
            return;
        }
    }
    printf("Room %s not found.\n", room_name);
}

void show_status(SmartHome *home) {
    printf("Current Status of Rooms:\n");
    for (int i = 0; i < home->room_count; i++) {
        printf("Room: %s - Status: %s, Brightness: %d%%\n", 
            home->rooms[i].name, 
            home->rooms[i].is_on ? "ON" : "OFF", 
            home->rooms[i].brightness);
    }
}

int main() {
    SmartHome my_home;
    initialize_home(&my_home);

    add_room(&my_home, "Living Room");
    add_room(&my_home, "Kitchen");
    add_room(&my_home, "Bedroom");
    
    int running = 1;
    char command[100];
    char room_name[MAX_NAME_LENGTH];
    int brightness;

    while (running) {
        printf("\nEnter command (on/off/brightness/status/quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "status") == 0) {
            show_status(&my_home);
        } else if (strcmp(command, "quit") == 0) {
            running = 0;
        } else {
            printf("Enter room name: ");
            fgets(room_name, sizeof(room_name), stdin);
            room_name[strcspn(room_name, "\n")] = 0; // Remove newline

            if (strcmp(command, "on") == 0) {
                turn_on_light(&my_home, room_name);
            } else if (strcmp(command, "off") == 0) {
                turn_off_light(&my_home, room_name);
            } else if (sscanf(command, "brightness %d", &brightness) == 1) {
                adjust_brightness(&my_home, room_name, brightness);
            } else {
                printf("Invalid command!\n");
            }
        }
    }

    return 0;
}