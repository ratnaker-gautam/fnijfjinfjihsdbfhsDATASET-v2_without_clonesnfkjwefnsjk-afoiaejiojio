//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef enum { SINGLE = 1, DOUBLE, SUITE } RoomType;

typedef struct {
    int roomNumber;
    RoomType type;
    int isBooked;
    char guestName[MAX_NAME_LEN];
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].type = (i % 3) + 1; // Rotate types: SINGLE, DOUBLE, SUITE
        hotelRooms[i].isBooked = 0;
        strcpy(hotelRooms[i].guestName, "");
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotelRooms[i].isBooked) {
            printf("Room Number: %d, Type: ", hotelRooms[i].roomNumber);
            switch(hotelRooms[i].type) {
                case SINGLE: printf("Single\n"); break;
                case DOUBLE: printf("Double\n"); break;
                case SUITE: printf("Suite\n"); break;
            }
        }
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    printf("\nEnter Room Number to Book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotelRooms[roomNumber - 1].isBooked) {
        printf("Invalid room number or room already booked!\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName); // Read string with spaces
    hotelRooms[roomNumber - 1].isBooked = 1;
    strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
    
    printf("Room %d booked successfully for %s!\n", roomNumber, guestName);
}

void checkoutRoom() {
    int roomNumber;
    printf("\nEnter Room Number to Checkout: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotelRooms[roomNumber - 1].isBooked) {
        printf("Invalid room number or room not booked!\n");
        return;
    }

    hotelRooms[roomNumber - 1].isBooked = 0;
    strcpy(hotelRooms[roomNumber - 1].guestName, "");
    
    printf("Room %d checked out successfully!\n", roomNumber);
}

void displayRoomInfo() {
    int roomNumber;
    printf("\nEnter Room Number to Display Info: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    Room room = hotelRooms[roomNumber - 1];
    printf("Room Number: %d\n", room.roomNumber);
    printf("Type: ");
    switch(room.type) {
        case SINGLE: printf("Single\n"); break;
        case DOUBLE: printf("Double\n"); break;
        case SUITE: printf("Suite\n"); break;
    }
    printf("Status: %s\n", room.isBooked ? "Booked" : "Available");
    if (room.isBooked) {
        printf("Guest Name: %s\n", room.guestName);
    }
}

void displayMenu() {
    printf("\n====================\n");
    printf(" HOTEL MANAGEMENT SYSTEM\n");
    printf("====================\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book Room\n");
    printf("3. Checkout Room\n");
    printf("4. Display Room Info\n");
    printf("5. Exit\n");
    printf("====================\n");
    printf("Select an option: ");
}

int main() {
    int choice;
    initializeRooms();

    do {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: displayAvailableRooms(); break;
            case 2: bookRoom(); break;
            case 3: checkoutRoom(); break;
            case 4: displayRoomInfo(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}