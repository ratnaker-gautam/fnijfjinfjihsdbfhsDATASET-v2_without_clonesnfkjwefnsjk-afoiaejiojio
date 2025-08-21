//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: curious
#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 50
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[NAME_LENGTH];
} Room;

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0;  // Mark room as available
        strcpy(hotel[i].guestName, "");  // No guest initially
    }
}

void bookRoom() {
    int roomChoice;
    char name[NAME_LENGTH];

    printf("Enter the room number you wish to book (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomChoice);
    
    if (roomChoice < 1 || roomChoice > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (hotel[roomChoice - 1].isBooked) {
        printf("Sorry, room %d is already booked.\n", roomChoice);
    } else {
        printf("Enter the guest name: ");
        scanf(" %[^\n]", name);  // Reading string with spaces
        hotel[roomChoice - 1].isBooked = 1;
        strcpy(hotel[roomChoice - 1].guestName, name);
        printf("Room %d has been successfully booked for %s!\n", roomChoice, name);
    }
}

void cancelBooking() {
    int roomChoice;
    
    printf("Enter the room number to cancel (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomChoice);
    
    if (roomChoice < 1 || roomChoice > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (!hotel[roomChoice - 1].isBooked) {
        printf("Room %d is not booked thus cannot be canceled.\n", roomChoice);
    } else {
        printf("Booking for room %d cancelled for %s.\n", roomChoice, hotel[roomChoice - 1].guestName);
        hotel[roomChoice - 1].isBooked = 0;
        strcpy(hotel[roomChoice - 1].guestName, "");  // Clearing the guest name
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isBooked) {
            printf("Room %d is available.\n", hotel[i].roomNumber);
        }
    }
}

void displayMenu() {
    printf("\nWelcome to The Curious Hotel Management System!\n");
    printf("----------------------------------------\n");
    printf("1. Book a Room\n");
    printf("2. Cancel a Booking\n");
    printf("3. Show Available Rooms\n");
    printf("4. Exit\n");
    printf("----------------------------------------\n");
}

int main() {
    int choice;
    initializeHotel();

    while (1) {
        displayMenu();
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookRoom();
                break;
            case 2:
                cancelBooking();
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                printf("Thank you for using our hotel management system! Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please choose again.\n");
        }
    }
    
    return 0;
}