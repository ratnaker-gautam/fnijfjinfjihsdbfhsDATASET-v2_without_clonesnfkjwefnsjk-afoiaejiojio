//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: realistic
#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[MAX_NAME_LEN];
} Room;

Room hotel[MAX_ROOMS];

// Function prototypes
void initializeRooms();
void displayRooms();
void bookRoom();
void checkoutRoom();

int main() {
    int choice;
    initializeRooms();

    do {
        printf("\nHotel Management System\n");
        printf("1. View Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Checkout a Room\n");
        printf("4. Exit\n");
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
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0; // 0 means available, 1 means booked
        strcpy(hotel[i].guestName, ""); // empty guest name
    }
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    printf("---------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked == 0) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
    printf("---------------------------------\n");
}

void bookRoom() {
    int roomNumber;
    char guestName[MAX_NAME_LEN];

    printf("Enter Room Number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (hotel[roomNumber - 1].isBooked) {
        printf("Sorry, Room %d is already booked.\n", roomNumber);
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName); // Read a string with spaces

    hotel[roomNumber - 1].isBooked = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);

    printf("Room %d successfully booked for %s.\n", roomNumber, guestName);
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter Room Number to checkout: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (!hotel[roomNumber - 1].isBooked) {
        printf("Room %d is not currently booked.\n", roomNumber);
        return;
    }

    hotel[roomNumber - 1].isBooked = 0;
    strcpy(hotel[roomNumber - 1].guestName, ""); // Clear guest name

    printf("Room %d has been checked out successfully.\n", roomNumber);
}