//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define ROOM_TYPE_COUNT 3

// Enum for room types
typedef enum {
    SINGLE,
    DOUBLE,
    SUITE
} RoomType;

// Structure for room information
typedef struct {
    int roomNumber;
    RoomType type;
    int isBooked;
    char guestName[50];
} Room;

// Function declarations
void initializeRooms(Room rooms[], int roomCount);
void bookRoom(Room rooms[], int roomCount);
void displayRooms(const Room rooms[], int roomCount);
void displayAvailableRooms(const Room rooms[], int roomCount);
void cancelBooking(Room rooms[], int roomCount);
void displayRoomTypes();

int main() {
    Room rooms[MAX_ROOMS];
    int roomCount = 10; // Number of rooms available in the hotel
    int choice;

    // Initialize the rooms
    initializeRooms(rooms, roomCount);

    do {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Cancel Booking\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms(rooms, roomCount);
                break;
            case 2:
                bookRoom(rooms, roomCount);
                break;
            case 3:
                cancelBooking(rooms, roomCount);
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

// Initialize the rooms with default values
void initializeRooms(Room rooms[], int roomCount) {
    for (int i = 0; i < roomCount; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].type = i % ROOM_TYPE_COUNT; // Assign types in a rotating manner
        rooms[i].isBooked = 0; // Initially, all rooms are available
        strcpy(rooms[i].guestName, ""); // No guest assigned
    }
}

// Display available rooms
void displayAvailableRooms(const Room rooms[], int roomCount) {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < roomCount; i++) {
        if (!rooms[i].isBooked) {
            printf("Room %d, Type: ", rooms[i].roomNumber);
            displayRoomTypes(rooms[i].type);
            printf("\n");
        }
    }
}

// Display room types by enum value
void displayRoomTypes(RoomType type) {
    switch (type) {
        case SINGLE:
            printf("Single");
            break;
        case DOUBLE:
            printf("Double");
            break;
        case SUITE:
            printf("Suite");
            break;
    }
}

// Book a room for a guest
void bookRoom(Room rooms[], int roomCount) {
    int roomNumber;
    char guestName[50];

    printf("Enter Room Number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > roomCount || rooms[roomNumber - 1].isBooked) {
        printf("Room not available or invalid room number!\n");
        return;
    }
    
    printf("Enter Guest Name: ");
    scanf("%s", guestName);
    
    rooms[roomNumber - 1].isBooked = 1; // Mark room as booked
    strcpy(rooms[roomNumber - 1].guestName, guestName);
    
    printf("Room %d successfully booked for %s.\n", roomNumber, guestName);
}

// Cancel a booking
void cancelBooking(Room rooms[], int roomCount) {
    int roomNumber;

    printf("Enter Room Number to cancel booking: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > roomCount || !rooms[roomNumber - 1].isBooked) {
        printf("No booking found or invalid room number!\n");
        return;
    }

    rooms[roomNumber - 1].isBooked = 0; // Mark room as available
    strcpy(rooms[roomNumber - 1].guestName, ""); // Clear guest name
    
    printf("Booking for Room %d has been cancelled.\n", roomNumber);
}