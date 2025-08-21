//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 30

// Structure for Room
typedef struct {
    int roomNumber;
    int isOccupied;
    char guestName[MAX_NAME_LENGTH];
} Room;

// Function prototypes
void initializeRooms(Room rooms[], int size);
void displayRooms(const Room rooms[], int size);
void bookRoom(Room rooms[], int size);
void checkOutRoom(Room rooms[], int size);
void displayMenu();

int main() {
    Room hotelRooms[MAX_ROOMS];
    int choice;
    
    initializeRooms(hotelRooms, MAX_ROOMS);
    
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms(hotelRooms, MAX_ROOMS);
                break;
            case 2:
                bookRoom(hotelRooms, MAX_ROOMS);
                break;
            case 3:
                checkOutRoom(hotelRooms, MAX_ROOMS);
                break;
            case 0:
                printf("Leaving the desecrated world of remnants. Stay safe out there!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

void initializeRooms(Room rooms[], int size) {
    for (int i = 0; i < size; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0; // Initially all rooms are vacant
        strcpy(rooms[i].guestName, ""); // No guests in the beginning
    }
}

void displayRooms(const Room rooms[], int size) {
    printf("\n======= Room Status =======\n");
    for (int i = 0; i < size; i++) {
        if (rooms[i].isOccupied) {
            printf("Room %d: Occupied by %s\n", rooms[i].roomNumber, rooms[i].guestName);
        } else {
            printf("Room %d: Vacant\n", rooms[i].roomNumber);
        }
    }
}

void bookRoom(Room rooms[], int size) {
    int roomNumber;
    char guest[MAX_NAME_LENGTH];

    printf("Enter room number to book (1-%d): ", size);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > size) {
        printf("Invalid room number!\n");
        return;
    }
    
    if (rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already booked. Select another one.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guest);
    
    rooms[roomNumber - 1].isOccupied = 1;
    strcpy(rooms[roomNumber - 1].guestName, guest);
    
    printf("Room %d booked successfully for %s.\n", roomNumber, guest);
}

void checkOutRoom(Room rooms[], int size) {
    int roomNumber;
    
    printf("Enter room number to check out (1-%d): ", size);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > size) {
        printf("Invalid room number!\n");
        return;
    }
    
    if (!rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already vacant.\n", roomNumber);
        return;
    }
    
    printf("Checking out %s from room %d.\n", rooms[roomNumber - 1].guestName, roomNumber);
    rooms[roomNumber - 1].isOccupied = 0;
    strcpy(rooms[roomNumber - 1].guestName, ""); // Reset guest name
}

void displayMenu() {
    printf("\n===== Post-Apocalyptic Hotel Management System =====\n");
    printf("1. View Room Status\n");
    printf("2. Book a Room\n");
    printf("3. Check Out a Room\n");
    printf("0. Exit\n");
}