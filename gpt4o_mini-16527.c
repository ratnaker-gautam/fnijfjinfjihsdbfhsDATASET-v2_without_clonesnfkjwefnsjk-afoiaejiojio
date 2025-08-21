//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int is_on;
    int brightness; // 0 (off) to 100 (fully bright)
} Room;

Room rooms[MAX_ROOMS];
int num_rooms = 0;

// Function to initialize rooms
void initialize_rooms() {
    strcpy(rooms[num_rooms++].name, "Living Room");
    strcpy(rooms[num_rooms++].name, "Kitchen");
    strcpy(rooms[num_rooms++].name, "Bedroom");
    strcpy(rooms[num_rooms++].name, "Bathroom");
}

// Function to display the menu
void display_menu() {
    printf("Smart Home Light Control\n");
    printf("-------------------------\n");
    printf("1. Show Room Status\n");
    printf("2. Turn On Light\n");
    printf("3. Turn Off Light\n");
    printf("4. Set Brightness\n");
    printf("5. Exit\n");
    printf("-------------------------\n");
}

// Function to show the status of the rooms
void show_status() {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room: %s, Status: %s, Brightness: %d\n", 
            rooms[i].name, 
            rooms[i].is_on ? "ON" : "OFF", 
            rooms[i].brightness);
    }
}

// Function to turn on the light in a specified room
void turn_on_light() {
    char room_name[MAX_NAME_LENGTH];
    printf("Enter the room name to turn on the light: ");
    scanf("%s", room_name);

    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            rooms[i].is_on = 1;
            rooms[i].brightness = 100; // Default brightness when turned on
            printf("Light in %s turned ON.\n", rooms[i].name);
            return;
        }
    }
    printf("Room not found!\n");
}

// Function to turn off the light in a specified room
void turn_off_light() {
    char room_name[MAX_NAME_LENGTH];
    printf("Enter the room name to turn off the light: ");
    scanf("%s", room_name);

    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            rooms[i].is_on = 0;
            rooms[i].brightness = 0; // brightness resets to 0 when turned off
            printf("Light in %s turned OFF.\n", rooms[i].name);
            return;
        }
    }
    printf("Room not found!\n");
}

// Function to set brightness in a specified room
void set_brightness() {
    char room_name[MAX_NAME_LENGTH];
    int brightness;
    
    printf("Enter the room name to set brightness: ");
    scanf("%s", room_name);

    printf("Enter brightness level (0 to 100): ");
    scanf("%d", &brightness);

    if (brightness < 0 || brightness > 100) {
        printf("Invalid brightness level. Please enter a value between 0 and 100.\n");
        return;
    }

    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(rooms[i].name, room_name) == 0) {
            if (rooms[i].is_on) {
                rooms[i].brightness = brightness;
                printf("Brightness in %s set to %d.\n", rooms[i].name, brightness);
            } else {
                printf("Light in %s is OFF. Please turn it ON first.\n", rooms[i].name);
            }
            return;
        }
    }
    printf("Room not found!\n");
}

int main() {
    int choice;
    
    // Initialize the rooms
    initialize_rooms();

    while (1) {
        display_menu();
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                show_status();
                break;
            case 2:
                turn_on_light();
                break;
            case 3:
                turn_off_light();
                break;
            case 4:
                set_brightness();
                break;
            case 5:
                printf("Exiting the Smart Home Light Control.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}