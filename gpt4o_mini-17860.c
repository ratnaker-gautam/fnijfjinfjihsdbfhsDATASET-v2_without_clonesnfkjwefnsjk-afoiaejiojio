//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LEN 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LEN];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0; // Many guests can be accommodated later
    }
    printf("🏨 Hotel Management System Initialized! 🌟\n");
}

void addGuest(int roomNumber, const char* guestName) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("⚠️ Invalid room number! Please choose a room between 1 and %d.\n", MAX_ROOMS);
        return;
    }
    
    if (hotel[roomNumber - 1].isOccupied == 1) {
        printf("🚫 Room %d is already occupied! Please check in another room.\n", roomNumber);
        return;
    }

    hotel[roomNumber - 1].isOccupied = 1;
    strncpy(hotel[roomNumber - 1].guestName, guestName, NAME_LEN);
    
    printf("🎉 Welcome, %s! You have been checked into room %d. Enjoy your stay! 🛏️\n", guestName, roomNumber);
}

void checkoutGuest(int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("⚠️ Invalid room number! Please choose a room between 1 and %d.\n", MAX_ROOMS);
        return;
    }
    
    if (hotel[roomNumber - 1].isOccupied == 0) {
        printf("🚫 Room %d is already vacant!\n", roomNumber);
        return;
    }

    printf("👋 Thank you for staying with us, %s! Room %d is now available for others. 🌈\n", hotel[roomNumber - 1].guestName, roomNumber);
    hotel[roomNumber - 1].isOccupied = 0; // Free the room
    memset(hotel[roomNumber - 1].guestName, 0, NAME_LEN); // Clear guest name
}

void viewRooms() {
    printf("🛎️ Room Status:\n");
    printf("Room Number | Guest Name         | Status\n");
    printf("------------|---------------------|---------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%11d | %-19s | %s\n", hotel[i].roomNumber,
                hotel[i].isOccupied ? hotel[i].guestName : "Vacant", 
                hotel[i].isOccupied ? "Occupied" : "Available");
    }
}

int main() {
    int choice, roomNumber;
    char guestName[NAME_LEN];

    initializeHotel();

    while(1) {
        printf("\n🏨 Welcome to the Hotel Management System! 🌟\n");
        printf("1. Add Guest\n");
        printf("2. Checkout Guest\n");
        printf("3. View Rooms\n");
        printf("4. Exit\n");
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter room number (1 to %d): ", MAX_ROOMS);
                scanf("%d", &roomNumber);
                printf("Enter guest name: ");
                scanf(" %[^\n]", guestName); // Read string with spaces
                addGuest(roomNumber, guestName);
                break;
            case 2:
                printf("Enter room number to checkout: ");
                scanf("%d", &roomNumber);
                checkoutGuest(roomNumber);
                break;
            case 3:
                viewRooms();
                break;
            case 4:
                printf("Exiting the Hotel Management System. Have a great day! 👋\n");
                exit(0);
            default:
                printf("⚠️ Invalid choice! Please select a correct option.\n");
        }
    }
    return 0;
}