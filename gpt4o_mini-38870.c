//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char customerName[NAME_LENGTH];
    int isBooked;
} Room;

// Array of rooms in the hotel
Room rooms[MAX_ROOMS];

// Function prototypes
void initializeRooms();
void displayRooms();
void bookRoom(int roomNumber, const char *customerName);
void cancelBooking(int roomNumber);
void viewBookings();

int main() {
    int choice, roomNumber;
    char customerName[NAME_LENGTH];

    initializeRooms();

    while (1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Cancel Booking\n");
        printf("4. View Bookings\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                printf("Enter room number to book (1-%d): ", MAX_ROOMS);
                scanf("%d", &roomNumber);
                printf("Enter customer name: ");
                scanf(" %[^\n]%*c", customerName); // Read string with spaces
                bookRoom(roomNumber, customerName);
                break;
            case 3:
                printf("Enter room number to cancel booking (1-%d): ", MAX_ROOMS);
                scanf("%d", &roomNumber);
                cancelBooking(roomNumber);
                break;
            case 4:
                viewBookings();
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    }
    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0;
        strcpy(rooms[i].customerName, "None");
    }
}

void displayRooms() {
    printf("\nRoom Number\tCustomer Name\tStatus\n");
    printf("-----------\t---------------\t------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", rooms[i].roomNumber, rooms[i].customerName, rooms[i].isBooked ? "Booked" : "Available");
    }
}

void bookRoom(int roomNumber, const char *customerName) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    if (rooms[roomNumber - 1].isBooked) {
        printf("Room %d is already booked.\n", roomNumber);
    } else {
        rooms[roomNumber - 1].isBooked = 1;
        strcpy(rooms[roomNumber - 1].customerName, customerName);
        printf("Room %d has been booked successfully for %s.\n", roomNumber, customerName);
    }
}

void cancelBooking(int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    if (!rooms[roomNumber - 1].isBooked) {
        printf("Room %d is not booked.\n", roomNumber);
    } else {
        rooms[roomNumber - 1].isBooked = 0;
        strcpy(rooms[roomNumber - 1].customerName, "None");
        printf("Booking for room %d has been canceled.\n", roomNumber);
    }
}

void viewBookings() {
    printf("\nCurrently Booked Rooms:\n");
    printf("Room Number\tCustomer Name\n");
    printf("-----------\t---------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked) {
            printf("%d\t\t%s\n", rooms[i].roomNumber, rooms[i].customerName);
        }
    }
}