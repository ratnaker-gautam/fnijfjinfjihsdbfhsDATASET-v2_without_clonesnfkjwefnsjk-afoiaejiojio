//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ROOMS 100

typedef struct {
    int roomNumber;
    char guestName[100];
    int isBooked;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isBooked = 0; // All rooms are initially available
    }
}

void displayRooms() {
    printf("\n--- Room List ---\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isBooked) {
            printf("Room %d: Booked by %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        } else {
            printf("Room %d: Available\n", hotelRooms[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[100];

    printf("Enter Room Number to Book (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotelRooms[roomNumber - 1].isBooked) {
        printf("Sorry, Room %d is already booked!\n", roomNumber);
    } else {
        printf("Enter Guest Name: ");
        scanf(" %[^\n]", guestName); // Using %[^\n] to read string with spaces
        hotelRooms[roomNumber - 1].isBooked = 1;
        strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
        printf("Room %d successfully booked for %s!\n", roomNumber, guestName);
    }
}

void cancelBooking() {
    int roomNumber;

    printf("Enter Room Number to Cancel Booking (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotelRooms[roomNumber - 1].isBooked) {
        printf("Room %d is not booked yet!\n", roomNumber);
    } else {
        hotelRooms[roomNumber - 1].isBooked = 0;
        printf("Booking for Room %d has been cancelled!\n", roomNumber);
    }
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Cancel a Booking\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    initializeRooms();

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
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
                printf("Thank you for using the Hotel Management System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}