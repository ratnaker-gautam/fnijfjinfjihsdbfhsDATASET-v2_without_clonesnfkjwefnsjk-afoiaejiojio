//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    int roomNumber;
    char customerName[50];
    int isBooked;  // 1 for booked, 0 for available
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int totalRooms;
} Hotel;

void initializeHotel(Hotel *hotel) {
    hotel->totalRooms = MAX_ROOMS;
    for (int i = 0; i < hotel->totalRooms; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isBooked = 0;
        strcpy(hotel->rooms[i].customerName, "");
    }
}

void displayAvailableRooms(Hotel *hotel) {
    printf("Available Rooms:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].isBooked == 0) {
            printf("Room Number: %d\n", hotel->rooms[i].roomNumber);
        }
    }
}

void bookRoom(Hotel *hotel) {
    int roomNumber;
    char customerName[50];
    
    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number.\n");
        return;
    }
    
    if (hotel->rooms[roomNumber - 1].isBooked == 1) {
        printf("Room %d is already booked.\n", roomNumber);
        return;
    }
    
    printf("Enter customer's name: ");
    scanf(" %[^\n]", customerName);
    
    hotel->rooms[roomNumber - 1].isBooked = 1;
    strcpy(hotel->rooms[roomNumber - 1].customerName, customerName);
    printf("Room %d booked successfully for %s.\n", roomNumber, customerName);
}

void checkoutRoom(Hotel *hotel) {
    int roomNumber;
    
    printf("Enter room number to checkout: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > hotel->totalRooms || hotel->rooms[roomNumber - 1].isBooked == 0) {
        printf("Invalid checkout attempt for room %d.\n", roomNumber);
        return;
    }
    
    hotel->rooms[roomNumber - 1].isBooked = 0;
    strcpy(hotel->rooms[roomNumber - 1].customerName, "");
    printf("Room %d checked out successfully.\n", roomNumber);
}

void displayBookings(Hotel *hotel) {
    printf("Current Bookings:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].isBooked == 1) {
            printf("Room Number: %d, Customer Name: %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].customerName);
        }
    }
}

void menu() {
    printf("\nHotel Management System\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Checkout from Room\n");
    printf("4. Display Current Bookings\n");
    printf("5. Exit\n");
}

int main() {
    Hotel hotel;
    int choice;

    initializeHotel(&hotel);

    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms(&hotel);
                break;
            case 2:
                bookRoom(&hotel);
                break;
            case 3:
                checkoutRoom(&hotel);
                break;
            case 4:
                displayBookings(&hotel);
                break;
            case 5:
                printf("Exiting the Hotel Management System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}