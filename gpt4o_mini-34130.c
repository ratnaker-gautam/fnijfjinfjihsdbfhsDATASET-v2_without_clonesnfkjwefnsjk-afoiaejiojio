//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define ROOM_NUMBER_LENGTH 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char roomNumber[ROOM_NUMBER_LENGTH];
    char guestName[MAX_NAME_LENGTH];
    int isOccupied; // 1 if the room is occupied, 0 if available
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        snprintf(hotelRooms[i].roomNumber, ROOM_NUMBER_LENGTH, "Room%d", i + 1);
        hotelRooms[i].isOccupied = 0; // Initialize all rooms as available
    }
}

void checkIn() {
    char roomNumber[ROOM_NUMBER_LENGTH];
    char guestName[MAX_NAME_LENGTH];

    printf("Enter Room Number: ");
    scanf("%s", roomNumber);
    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName); // allowing spaces in the name

    for(int i = 0; i < MAX_ROOMS; i++) {
        if(strcmp(hotelRooms[i].roomNumber, roomNumber) == 0) {
            if(hotelRooms[i].isOccupied) {
                printf("Error: Room %s is already occupied.\n", roomNumber);
                return;
            } else {
                strcpy(hotelRooms[i].guestName, guestName);
                hotelRooms[i].isOccupied = 1; // Mark as occupied
                printf("Checked in successfully to %s.\n", roomNumber);
                return;
            }
        }
    }
    printf("Error: Room %s does not exist.\n", roomNumber);
}

void checkOut() {
    char roomNumber[ROOM_NUMBER_LENGTH];

    printf("Enter Room Number: ");
    scanf("%s", roomNumber);

    for(int i = 0; i < MAX_ROOMS; i++) {
        if(strcmp(hotelRooms[i].roomNumber, roomNumber) == 0) {
            if(!hotelRooms[i].isOccupied) {
                printf("Error: Room %s is not occupied.\n", roomNumber);
                return;
            } else {
                hotelRooms[i].isOccupied = 0; // Mark as available
                printf("Checked out successfully from %s.\n", roomNumber);
                return;
            }
        }
    }
    printf("Error: Room %s does not exist.\n", roomNumber);
}

void viewRooms() {
    printf("\nCurrent Room Status:\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        printf("Room Number: %s, Occupied: %s\n", hotelRooms[i].roomNumber, 
            hotelRooms[i].isOccupied ? "Yes" : "No");
        if(hotelRooms[i].isOccupied) {
            printf("  Guest Name: %s\n", hotelRooms[i].guestName);
        }
    }
}

int main() {
    int choice;
    initializeRooms();

    while(1) {
        printf("\nHotel Management System\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. View Rooms\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                checkIn();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                viewRooms();
                break;
            case 4:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}