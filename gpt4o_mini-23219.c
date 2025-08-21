//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_NAME_LENGTH 30

typedef struct {
    char name[ROOM_NAME_LENGTH];
    int is_light_on;
} Room;

Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_rooms() {
    strcpy(rooms[0].name, "Living Room");
    strcpy(rooms[1].name, "Kitchen");
    strcpy(rooms[2].name, "Bedroom");
    strcpy(rooms[3].name, "Bathroom");
    strcpy(rooms[4].name, "Garage");
    room_count = 5; // Initialize with 5 rooms
}

void display_rooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < room_count; i++) {
        printf("%d. %s - Light is %s\n", i + 1, rooms[i].name, 
            rooms[i].is_light_on ? "ON" : "OFF");
    }
    printf("\n");
}

void toggle_light(int room_index) {
    rooms[room_index].is_light_on = !rooms[room_index].is_light_on;
    printf("Light in %s is now %s.\n", rooms[room_index].name, 
        rooms[room_index].is_light_on ? "ON" : "OFF");
}

void control_lights() {
    int choice;
    do {
        display_rooms();
        printf("Select a room to toggle light (1-%d) or 0 to exit: ", room_count);
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= room_count) {
            toggle_light(choice - 1);
        } else if (choice != 0) {
            printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 0);
}

void add_room() {
    if (room_count >= MAX_ROOMS) {
        printf("Cannot add more rooms. Maximum limit reached!\n");
        return;
    }
    
    char room_name[ROOM_NAME_LENGTH];
    printf("Enter the name of the new room: ");
    scanf("%s", room_name);

    strcpy(rooms[room_count].name, room_name);
    rooms[room_count].is_light_on = 0; // Initialize light as OFF
    room_count++;
    printf("Room '%s' added successfully!\n", room_name);
}

void remove_room() {
    if (room_count == 0) {
        printf("No rooms available to remove.\n");
        return;
    }
    
    int choice;
    printf("Select a room to remove (1-%d): ", room_count);
    scanf("%d", &choice);
    
    if (choice < 1 || choice > room_count) {
        printf("Invalid choice!\n");
        return;
    }
    
    for (int i = choice - 1; i < room_count - 1; i++) {
        rooms[i] = rooms[i + 1];
    }
    
    room_count--;
    printf("Room removed successfully!\n");
}

void main_menu() {
    int option;
    do {
        printf("\nSmart Home Light Control System\n");
        printf("1. Control Lights\n");
        printf("2. Add Room\n");
        printf("3. Remove Room\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &option);
        
        switch (option) {
            case 1:
                control_lights();
                break;
            case 2:
                add_room();
                break;
            case 3:
                remove_room();
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (option != 4);
}

int main() {
    initialize_rooms();
    main_menu();
    return 0;
}