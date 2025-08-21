//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

// Structure to define a room
typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

// Function prototypes
void initializeRooms(Room rooms[], int size);
void displayRooms(Room rooms[], int size);
void bookRoom(Room rooms[], int size);
void checkOutRoom(Room rooms[], int size);
void displayMenu();

int main() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms, MAX_ROOMS);

    int choice;

    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayRooms(rooms, MAX_ROOMS);
                break;
            case 2:
                bookRoom(rooms, MAX_ROOMS);
                break;
            case 3:
                checkOutRoom(rooms, MAX_ROOMS);
                break;
            case 4:
                printf("Exiting the system. Have a great day!\n");
                break;
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    } while (choice != 4);

    return 0;
}

void initializeRooms(Room rooms[], int size) {
    for (int i = 0; i < size; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0; // 0 means not occupied
        strcpy(rooms[i].guestName, ""); // Empty name
    }
}

void displayRooms(Room rooms[], int size) {
    printf("\nRoom No\tGuest Name\tOccupied\n");
    printf("--------------------------------------\n");
    for (int i = 0; i < size; i++) {
        if (rooms[i].isOccupied) {
            printf("%d\t%s\tYes\n", rooms[i].roomNumber, rooms[i].guestName);
        } else {
            printf("%d\tN/A\t\tNo\n", rooms[i].roomNumber);
        }
    }
    printf("--------------------------------------\n");
}

void bookRoom(Room rooms[], int size) {
    int roomNumber;
    char guestName[NAME_LENGTH];

    printf("Enter the room number to book (1-%d): ", size);
    scanf("%d", &roomNumber);
    
    if(roomNumber < 1 || roomNumber > size) {
        printf("Invalid room number. Please try again.\n");
        return;
    }
    
    if (rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber);
    } else {
        printf("Enter the guest name: ");
        scanf(" %[^\n]", guestName); // Read string with spaces
        rooms[roomNumber - 1].isOccupied = 1; // Mark room as occupied
        strcpy(rooms[roomNumber - 1].guestName, guestName);
        printf("Room %d successfully booked for %s!\n", roomNumber, guestName);
    }
}

void checkOutRoom(Room rooms[], int size) {
    int roomNumber;

    printf("Enter the room number to check out (1-%d): ", size);
    scanf("%d", &roomNumber);
    
    if(roomNumber < 1 || roomNumber > size) {
        printf("Invalid room number. Please try again.\n");
        return;
    }
    
    if (!rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not occupied.\n", roomNumber);
    } else {
        rooms[roomNumber - 1].isOccupied = 0; // Mark room as not occupied
        strcpy(rooms[roomNumber - 1].guestName, ""); // Clear guest name
        printf("Successfully checked out from room %d!\n", roomNumber);
    }
}

void displayMenu() {
    printf("\n=== Hotel Management System ===\n");
    printf("1. Display Rooms\n");
    printf("2. Book Room\n");
    printf("3. Check Out Room\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}