//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_NUM_LENGTH 5

typedef struct {
    char roomNumber[ROOM_NUM_LENGTH];
    int isBooked;
} Room;

Room rooms[MAX_ROOMS];

void initRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(rooms[i].roomNumber, "R%d", i + 1);
        rooms[i].isBooked = 0;
    }
}

void displayRooms() {
    printf("Room Number\tStatus\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%s\t\t%s\n", rooms[i].roomNumber, rooms[i].isBooked ? "Booked" : "Available");
    }
}

void bookRoom() {
    char roomNumber[ROOM_NUM_LENGTH];
    printf("Enter Room Number to Book (e.g. R1): ");
    scanf("%s", roomNumber);
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(rooms[i].roomNumber, roomNumber) == 0) {
            if (rooms[i].isBooked) {
                printf("Room %s is already booked!\n", roomNumber);
            } else {
                rooms[i].isBooked = 1;
                printf("Room %s has been successfully booked.\n", roomNumber);
            }
            return;
        }
    }
    printf("Room %s not found.\n", roomNumber);
}

void checkOutRoom() {
    char roomNumber[ROOM_NUM_LENGTH];
    printf("Enter Room Number to Check Out (e.g. R1): ");
    scanf("%s", roomNumber);
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(rooms[i].roomNumber, roomNumber) == 0) {
            if (!rooms[i].isBooked) {
                printf("Room %s is already available!\n", roomNumber);
            } else {
                rooms[i].isBooked = 0;
                printf("Room %s has been successfully checked out.\n", roomNumber);
            }
            return;
        }
    }
    printf("Room %s not found.\n", roomNumber);
}

int main() {
    int choice;
    initRooms();
    
    do {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Check Out Room\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkOutRoom();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}