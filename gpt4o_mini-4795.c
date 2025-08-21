//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0; // 0 means available
    }
}

void checkIn() {
    int roomNumber;
    char guestName[NAME_LENGTH];
    
    printf("Enter room number to check in (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || rooms[roomNumber - 1].isOccupied) {
        printf("Room not available for check-in.\n");
        return;
    }
    
    printf("Enter guest name: ");
    scanf("%s", guestName);
    
    rooms[roomNumber - 1].isOccupied = 1; 
    strcpy(rooms[roomNumber - 1].guestName, guestName);
    printf("Checked in %s to room %d successfully.\n", guestName, roomNumber);
}

void checkOut() {
    int roomNumber;
    printf("Enter room number to check out (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].isOccupied) {
        printf("Room not occupied or invalid room number.\n");
        return;
    }
    
    rooms[roomNumber - 1].isOccupied = 0; 
    printf("Checked out from room %d successfully.\n", roomNumber);
    strcpy(rooms[roomNumber - 1].guestName, ""); // Clear the guest name
}

void viewRooms() {
    printf("Room Number\tGuest Name\tStatus\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", rooms[i].roomNumber, rooms[i].isOccupied ? rooms[i].guestName : "Available", rooms[i].isOccupied ? "Occupied" : "Available");
    }
}

void roomStatus() {
    printf("Enter room number to check status (1 to %d): ", MAX_ROOMS);
    int roomNumber;
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    
    printf("Room %d is currently %s.\n", roomNumber, rooms[roomNumber - 1].isOccupied ? "Occupied" : "Available");
}

int main() {
    int choice;
    initializeRooms();
    
    while (1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. View Rooms\n");
        printf("4. Room Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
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
                roomStatus();
                break;
            case 5:
                printf("Exiting system.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    return 0;
}