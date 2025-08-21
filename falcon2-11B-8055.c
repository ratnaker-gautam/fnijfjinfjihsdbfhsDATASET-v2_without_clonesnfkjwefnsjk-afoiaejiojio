//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50
#define MAX_ADDRESS_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_DESCRIPTION_LENGTH 100

struct Room {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int price;
    int isOccupied;
};

typedef struct Room Room;

int main() {
    Room rooms[MAX_ROOMS];
    int num_rooms = 0;
    int choice;
    char input_str[100];

    // Initialize the rooms array
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].address[0] = '\0';
        rooms[i].phone[0] = '\0';
        rooms[i].description[0] = '\0';
        rooms[i].price = 0;
        rooms[i].isOccupied = 0;
    }

    // Display the menu
    printf("Hotel Management System\n");
    printf("-------------------------\n");
    printf("1. Add a new room\n");
    printf("2. Display all rooms\n");
    printf("3. Search for a room\n");
    printf("4. Occupy a room\n");
    printf("5. Release a room\n");
    printf("6. Exit\n");
    printf("-------------------------\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Process the user's choice
    while (choice!= 6) {
        switch (choice) {
            case 1:
                // Add a new room
                printf("Enter the room name: ");
                scanf("%s", input_str);
                printf("Enter the room address: ");
                scanf("%s", input_str);
                printf("Enter the room phone number: ");
                scanf("%s", input_str);
                printf("Enter the room description: ");
                scanf("%s", input_str);
                printf("Enter the room price: ");
                scanf("%d", &rooms[num_rooms].price);
                rooms[num_rooms].name[0] = input_str[0];
                strcpy(rooms[num_rooms].address, input_str);
                strcpy(rooms[num_rooms].phone, input_str);
                strcpy(rooms[num_rooms].description, input_str);
                num_rooms++;
                printf("Room added successfully!\n");
                break;
            case 2:
                // Display all rooms
                printf("Rooms:\n");
                for (int i = 0; i < num_rooms; i++) {
                    printf("Room %d: %s\n", i+1, rooms[i].name);
                }
                break;
            case 3:
                // Search for a room
                printf("Enter the room name: ");
                scanf("%s", input_str);
                for (int i = 0; i < num_rooms; i++) {
                    if (strcmp(rooms[i].name, input_str) == 0) {
                        printf("Room %d found!\n", i+1);
                        break;
                    }
                }
                break;
            case 4:
                // Occupy a room
                printf("Enter the room number: ");
                scanf("%d", &choice);
                if (choice >= 0 && choice <= num_rooms) {
                    rooms[choice].isOccupied = 1;
                    printf("Room %d occupied!\n", choice+1);
                } else {
                    printf("Invalid room number!\n");
                }
                break;
            case 5:
                // Release a room
                printf("Enter the room number: ");
                scanf("%d", &choice);
                if (choice >= 0 && choice <= num_rooms) {
                    if (rooms[choice].isOccupied == 1) {
                        rooms[choice].isOccupied = 0;
                        printf("Room %d released!\n", choice+1);
                    } else {
                        printf("Room %d is not occupied!\n", choice+1);
                    }
                } else {
                    printf("Invalid room number!\n");
                }
                break;
            default:
                printf("Invalid choice!\n");
                break;
        }
        printf("Enter your choice: ");
        scanf("%d", &choice);
    }
    return 0;
}