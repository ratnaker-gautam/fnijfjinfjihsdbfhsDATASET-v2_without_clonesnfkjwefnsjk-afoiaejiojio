//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50
#define MAX_GUESTS 200

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int stayDuration; // in days
    int isOccupied; // 1 for occupied, 0 for not occupied
} Room;

Room hotel[MAX_ROOMS];

// Function to initialize the hotel rooms
void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1; // Room number starts from 1
        hotel[i].isOccupied = 0; // All rooms are initially not occupied
        strcpy(hotel[i].guestName, ""); // Clear guest name
        hotel[i].stayDuration = 0; // Clear stay duration
    }
}

// Function to display room status
void displayRooms() {
    printf("\n--- Room Status ---\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s (Stay Duration: %d days)\n", 
               hotel[i].roomNumber, 
               hotel[i].isOccupied ? hotel[i].guestName : "Available", 
               hotel[i].stayDuration);
    }
}

// Function to check-in a guest
void checkInGuest() {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int stayDuration;

    printf("Enter room number to check in: ");
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for array indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Oops! That's not even a room number! 😂\n");
        return;
    }

    if (hotel[roomNumber].isOccupied) {
        printf("Room %d is already occupied! You might need to book a tent instead! 🏕️\n", roomNumber + 1);
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guestName);
    printf("Enter stay duration (in days): ");
    scanf("%d", &stayDuration);
    
    // Check if stay duration is valid
    if (stayDuration <= 0) {
        printf("Did you mistype? Duration must be a positive number!\n");
        return;
    }

    // Check-in the guest
    hotel[roomNumber].isOccupied = 1;
    strcpy(hotel[roomNumber].guestName, guestName);
    hotel[roomNumber].stayDuration = stayDuration;

    printf("Success! Welcome %s to Room %d! Enjoy your stay!\n", guestName, roomNumber + 1);
}

// Function to check-out a guest
void checkOutGuest() {
    int roomNumber;

    printf("Enter room number to check out: ");
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for array indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Oops! That's not even a room number! 😂\n");
        return;
    }

    if (!hotel[roomNumber].isOccupied) {
        printf("Room %d is empty! Is someone hiding under the bed? 🛏️\n", roomNumber + 1);
        return;
    }

    printf("Goodbye %s! Hope you had an amazing stay in Room %d! 🚪", hotel[roomNumber].guestName, roomNumber + 1);
    hotel[roomNumber].isOccupied = 0; // Free up the room
    strcpy(hotel[roomNumber].guestName, ""); // Clear guest name
    hotel[roomNumber].stayDuration = 0; // Reset duration
    printf(" You forgot your snacks! 😋\n");
}

// Main program loop
int main() {
    initializeHotel();
    int choice;

    while (1) {
        printf("\n--- Welcome to the Silly Hotel Management System! ---\n");
        printf("1. Display Room Status\n");
        printf("2. Check-In a Guest\n");
        printf("3. Check-Out a Guest\n");
        printf("4. Exit\n");
        printf("Please select an option (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                checkInGuest();
                break;
            case 3:
                checkOutGuest();
                break;
            case 4:
                printf("Thank you for using our Silly Hotel Management System! Have a great day! 🍹\n");
                exit(0);
            default:
                printf("Invalid choice! Did you fall asleep while choosing? 😴\n");
        }
    }
    return 0;
}