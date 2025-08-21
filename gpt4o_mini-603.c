//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isBooked; // 1 if booked, 0 if available
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms();
void displayMenu();
void bookRoom();
void checkOut();
void displayRoomStatus();
void clearBuffer();

int main() {
    int choice;
    initializeRooms();

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearBuffer();
        
        switch (choice) {
            case 1:
                bookRoom();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                displayRoomStatus();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0; // All rooms are initially available
        strcpy(hotel[i].guestName, ""); // No guest assigned
    }
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Book a Room\n");
    printf("2. Check-out\n");
    printf("3. Display Room Status\n");
    printf("4. Exit\n");
}

void bookRoom() {
    int roomNumber;
    char guestName[NAME_LENGTH];

    printf("Enter room number to book (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    clearBuffer();

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    
    if (hotel[roomNumber - 1].isBooked) {
        printf("Room %d is already booked.\n", roomNumber);
    } else {
        printf("Enter guest name: ");
        fgets(guestName, NAME_LENGTH, stdin);
        guestName[strcspn(guestName, "\n")] = 0; // Remove trailing newline

        hotel[roomNumber - 1].isBooked = 1;
        strcpy(hotel[roomNumber - 1].guestName, guestName);
        printf("Room %d successfully booked for %s.\n", roomNumber, guestName);
    }
}

void checkOut() {
    int roomNumber;

    printf("Enter room number to check-out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    clearBuffer();

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (!hotel[roomNumber - 1].isBooked) {
        printf("Room %d is already available.\n", roomNumber);
    } else {
        hotel[roomNumber - 1].isBooked = 0;
        strcpy(hotel[roomNumber - 1].guestName, "");
        printf("Room %d has been checked out successfully.\n", roomNumber);
    }
}

void displayRoomStatus() {
    printf("\n--- Room Status ---\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked) {
            printf("Room %d: Booked by %s\n", hotel[i].roomNumber, hotel[i].guestName);
        } else {
            printf("Room %d: Available\n", hotel[i].roomNumber);
        }
    }
}

void clearBuffer() {
    while (getchar() != '\n'); // clear input buffer
}