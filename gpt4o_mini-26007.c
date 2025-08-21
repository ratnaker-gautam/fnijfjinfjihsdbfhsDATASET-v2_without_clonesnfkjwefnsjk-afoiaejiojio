//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROOMS 10
#define NAME_LENGTH 50
#define MAX_BOOKINGS 100

typedef struct {
    int roomNumber;
    bool isAvailable;
    char customerName[NAME_LENGTH];
} Room;

typedef struct {
    int bookingId;
    char customerName[NAME_LENGTH];
    int roomNumber;
} Booking;

Room rooms[MAX_ROOMS];
Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isAvailable = true;
        strcpy(rooms[i].customerName, "Not Booked");
    }
}

void displayRooms() {
    printf("Room Number\tStatus\t\tCustomer Name\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", 
               rooms[i].roomNumber, 
               rooms[i].isAvailable ? "Available" : "Not Available", 
               rooms[i].customerName);
    }
}

void bookRoom() {
    int roomNumber;
    char customerName[NAME_LENGTH];

    printf("Enter room number to book (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number! Please enter a valid number.\n");
        return;
    }

    roomNumber--; // Adjust for zero-based index

    if (!rooms[roomNumber].isAvailable) {
        printf("Room %d is already booked by %s!\n", rooms[roomNumber].roomNumber, rooms[roomNumber].customerName);
        return;
    }

    printf("Enter your name: ");
    scanf(" %[^\n]", customerName);
    
    if (strlen(customerName) == 0) {
        printf("Name cannot be empty!\n");
        return;
    }

    rooms[roomNumber].isAvailable = false;
    strcpy(rooms[roomNumber].customerName, customerName);
    
    bookings[bookingCount].bookingId = bookingCount + 1;
    bookings[bookingCount].roomNumber = rooms[roomNumber].roomNumber;
    strcpy(bookings[bookingCount].customerName, customerName);
    bookingCount++;

    printf("Room %d successfully booked for %s.\n", rooms[roomNumber].roomNumber, customerName);
}

void cancelBooking() {
    int bookingId;
    printf("Enter booking ID to cancel: ");
    scanf("%d", &bookingId);

    if (bookingId < 1 || bookingId > bookingCount) {
        printf("Invalid booking ID!\n");
        return;
    }

    bookingId--; // Adjust for zero-based index
    int roomNumber = bookings[bookingId].roomNumber - 1;

    rooms[roomNumber].isAvailable = true;
    strcpy(rooms[roomNumber].customerName, "Not Booked");

    printf("Booking ID %d for room %d cancelled.\n", bookings[bookingId].bookingId, rooms[roomNumber].roomNumber);
    
    // Shift bookings
    for (int i = bookingId; i < bookingCount - 1; i++) {
        bookings[i] = bookings[i + 1];
    }
    bookingCount--;
}

void displayBookings() {
    printf("Booking ID\tCustomer Name\tRoom Number\n");
    for (int i = 0; i < bookingCount; i++) {
        printf("%d\t\t%s\t\t%d\n", 
               bookings[i].bookingId, 
               bookings[i].customerName, 
               bookings[i].roomNumber);
    }
}

void safeRun() {
    int choice;
    while (true) {
        printf("\nHotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Cancel Booking\n");
        printf("4. Display Bookings\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while(getchar() != '\n'); // clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                cancelBooking();
                break;
            case 4:
                displayBookings();
                break;
            case 5:
                printf("Exiting the system...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }
}

int main() {
    initializeRooms();
    safeRun();
    return 0;
}