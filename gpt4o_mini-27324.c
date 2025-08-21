//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define NAME_LENGTH 30

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isBooked; // 1 for booked, 0 for available
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isBooked = 0;
        strcpy(hotelRooms[i].guestName, "None");
    }
}

void displayRooms() {
    printf("\nList of Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isBooked) {
            printf("Room %d - Booked by %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        } else {
            printf("Room %d - Available!\n", hotelRooms[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[NAME_LENGTH];
    
    printf("Enter the room number you want to book (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Oops! That room number is invalid!\n");
        return;
    }
    
    if (hotelRooms[roomNumber - 1].isBooked) {
        printf("Yikes! Room %d is already booked by %s!\n", roomNumber, hotelRooms[roomNumber - 1].guestName);
    } else {
        printf("Enter your name: ");
        scanf("%s", guestName);
        hotelRooms[roomNumber - 1].isBooked = 1;
        strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
        printf("Hooray! Room %d has been successfully booked for %s!\n", roomNumber, guestName);
    }
}

void checkoutRoom() {
    int roomNumber;
    
    printf("Enter the room number you wish to check out from (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Oops! That room number is invalid!\n");
        return;
    }
    
    if (hotelRooms[roomNumber - 1].isBooked) {
        printf("Goodbye, %s! Thank you for staying in Room %d!\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
        hotelRooms[roomNumber - 1].isBooked = 0;
        strcpy(hotelRooms[roomNumber - 1].guestName, "None");
    } else {
        printf("Hmm... Room %d is not booked, no checkout needed!\n", roomNumber);
    }
}

void mainMenu() {
    int choice = 0;
    while (choice != 5) {
        printf("\n=== Welcome to the Hotel Management System! ===\n");
        printf("1. Display Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Checkout Room\n");
        printf("4. Display All Bookings\n");
        printf("5. Exit\n");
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
            checkoutRoom();
            break;
        case 4:
            displayRooms(); // Displaying all rooms shows bookings too.
            break;
        case 5:
            printf("Thank you for using the Hotel Management System! Have a great day!\n");
            break;
        default:
            printf("Oh no! Invalid choice, please try again!\n");
            break;
        }
    }
}

int main() {
    printf("Initializing Hotel Rooms...\n");
    initializeRooms();
    mainMenu();
    return 0;
}