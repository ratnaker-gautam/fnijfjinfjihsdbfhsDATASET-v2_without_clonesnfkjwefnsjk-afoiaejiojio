//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[NAME_LENGTH];
} Room;

Room hotelRooms[MAX_ROOMS];

// Function declarations
void initializeRooms();
void displayRooms();
void bookRoom();
void checkAvailability();
void displayBookingInfo();

int main() {
    int choice;

    initializeRooms();
    
    while (1) {
        printf("\n***** Hotel Management System *****\n");
        printf("1. Display Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Check Room Availability\n");
        printf("4. Display Booking Information\n");
        printf("5. Exit\n");
        printf("************************************\n");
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
                checkAvailability();
                break;
            case 4:
                displayBookingInfo();
                break;
            case 5:
                printf("Thank you for using the Hotel Management System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isBooked = 0; // 0 means available
        strcpy(hotelRooms[i].guestName, "");
    }
}

void displayRooms() {
    printf("\nRoom Number\tStatus\n");
    printf("-------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\n", hotelRooms[i].roomNumber, hotelRooms[i].isBooked ? "Booked" : "Available");
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[NAME_LENGTH];

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (hotelRooms[roomNumber - 1].isBooked) {
        printf("Room %d is already booked. Please choose another room.\n", roomNumber);
    } else {
        printf("Enter guest name: ");
        scanf("%s", guestName);
        hotelRooms[roomNumber - 1].isBooked = 1;
        strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
        printf("Room %d has been successfully booked for %s.\n", roomNumber, guestName);
    }
}

void checkAvailability() {
    int availableCount = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotelRooms[i].isBooked) {
            availableCount++;
        }
    }
    printf("Total available rooms: %d\n", availableCount);
}

void displayBookingInfo() {
    printf("\nBooking Information:\n");
    printf("Room Number\tGuest Name\n");
    printf("-------------------------\n");

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isBooked) {
            printf("%d\t\t%s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        }
    }
}