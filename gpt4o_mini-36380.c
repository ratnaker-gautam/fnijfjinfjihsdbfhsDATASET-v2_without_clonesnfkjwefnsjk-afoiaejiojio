//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50
#define ADDRESS_LENGTH 100

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    char checkInDate[11];
    char checkOutDate[11];
    int isBooked;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0;
    }
}

void displayAvailableRooms() {
    printf("\n--- Available Rooms for Your Romantic Getaway ---\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].isBooked) {
            printf("Room Number: %d\n", rooms[i].roomNumber);
        }
    }
    printf("-----------------------------------------------\n");
}

void bookRoom() {
    int roomNumber;
    printf("Enter the room number you wish to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || rooms[roomNumber - 1].isBooked) {
        printf("Sorry, this room is not available. Please choose another room!\n");
        return;
    }

    printf("Enter your name: ");
    scanf(" %[^\n]", rooms[roomNumber - 1].guestName);
    
    printf("Enter check-in date (YYYY-MM-DD): ");
    scanf("%s", rooms[roomNumber - 1].checkInDate);
    
    printf("Enter check-out date (YYYY-MM-DD): ");
    scanf("%s", rooms[roomNumber - 1].checkOutDate);
    
    rooms[roomNumber - 1].isBooked = 1;
    
    printf("\nYour romantic escape is confirmed in room number %d!\n", roomNumber);
}

void displayGuests() {
    printf("\n--- Current Bookings ---\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked) {
            printf("Room Number: %d, Guest Name: %s, Check-In: %s, Check-Out: %s\n",
                   rooms[i].roomNumber,
                   rooms[i].guestName,
                   rooms[i].checkInDate,
                   rooms[i].checkOutDate);
        }
    }
    printf("-----------------------------------------------\n");
}

void checkOut() {
    int roomNumber;
    printf("Enter your room number to check out: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].isBooked) {
        printf("This room is not currently booked. Please check again!\n");
        return;
    }

    printf("Thank you, %s! You've been an extraordinary guest. Come back soon!\n", rooms[roomNumber - 1].guestName);
    rooms[roomNumber - 1].isBooked = 0;
    memset(rooms[roomNumber - 1].guestName, 0, sizeof(rooms[roomNumber - 1].guestName));
}

void displayMenu() {
    printf("\n--- Welcome to the Romance Hotel Management System ---\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. View Current Guests\n");
    printf("4. Check Out\n");
    printf("5. Exit\n");
}

int main() {
    initializeRooms();
    
    int choice;
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                displayGuests();
                break;
            case 4:
                checkOut();
                break;
            case 5:
                printf("Thank you for choosing our hotel for your romantic getaway. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice, please select again.\n");
        }
    }
    
    return 0;
}