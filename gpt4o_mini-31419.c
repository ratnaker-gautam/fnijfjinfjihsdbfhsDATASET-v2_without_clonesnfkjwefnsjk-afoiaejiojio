//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LEN 50

typedef struct {
    int roomNumber;
    int isOccupied;
    char guestName[NAME_LEN];
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0; // 0 means available, 1 means occupied
        strcpy(hotel[i].guestName, ""); // Initialize guest name as empty
    }
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied == 0) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
}

void checkIn() {
    char guest[NAME_LEN];
    int roomNumber;

    displayRooms();
    if (getchar() == '\n') {
        printf("Enter Room Number for check-in: ");
        scanf("%d", &roomNumber);
        printf("Enter Guest Name: ");
        scanf(" %[^\n]", guest); // Read string with spaces

        if (roomNumber > 0 && roomNumber <= MAX_ROOMS && hotel[roomNumber - 1].isOccupied == 0) {
            hotel[roomNumber - 1].isOccupied = 1;
            strcpy(hotel[roomNumber - 1].guestName, guest);
            printf("✅ Check-In Successful! Welcome, %s!\n", guest);
        } else {
            printf("💔 Sorry, this room is not available.\n");
        }
    }
}

void checkOut() {
    int roomNumber;

    printf("Enter Room Number for check-out: ");
    scanf("%d", &roomNumber);

    if (roomNumber > 0 && roomNumber <= MAX_ROOMS && hotel[roomNumber - 1].isOccupied == 1) {
        printf("Goodbye, %s! Have a great day!\n", hotel[roomNumber - 1].guestName);
        hotel[roomNumber - 1].isOccupied = 0;
        strcpy(hotel[roomNumber - 1].guestName, ""); // Clear guest name
    } else {
        printf("💔 Error! Room is already vacant or doesn't exist.\n");
    }
}

void showMenu() {
    printf("\n🏨 Welcome to the Hotel Management System! 🏨\n");
    printf("1. Check In\n");
    printf("2. Check Out\n");
    printf("3. Display Available Rooms\n");
    printf("4. Exit\n");
    printf("Please select an option: ");
}

int main() {
    int choice;

    initializeRooms();

    while (1) {
        showMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                checkIn();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                displayRooms();
                break;
            case 4:
                printf("👋 Thank you for using the Hotel Management System! Goodbye!\n");
                exit(0);
            default:
                printf("🚫 Invalid option! Please try again.\n");
        }
    }
    return 0;
}