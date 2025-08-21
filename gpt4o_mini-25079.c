//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: lively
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

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0;
        strcpy(rooms[i].guestName, ""); // Initialize with empty guest name
    }
}

void displayRooms() {
    printf("\nRoom Status:\n");
    printf("Room No\tGuest Name\tStatus\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isOccupied) {
            printf("%d\t%s\tOccupied\n", rooms[i].roomNumber, rooms[i].guestName);
        } else {
            printf("%d\tN/A\tAvailable\n", rooms[i].roomNumber);
        }
    }
}

void checkIn() {
    int roomNumber;
    char guestName[NAME_LEN];

    printf("Enter Room Number to Check-in: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number! Please enter a number between 1 and %d.\n", MAX_ROOMS);
        return;
    }

    if (rooms[roomNumber - 1].isOccupied) {
        printf("Room already occupied! Please select another room.\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName);  // Scan the entire line including spaces
    rooms[roomNumber - 1].isOccupied = 1;
    strcpy(rooms[roomNumber - 1].guestName, guestName);
    printf("Check-in successful! Welcome, %s!\n", guestName);
}

void checkOut() {
    int roomNumber;

    printf("Enter Room Number to Check-out: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number! Please enter a number between 1 and %d.\n", MAX_ROOMS);
        return;
    }

    if (!rooms[roomNumber - 1].isOccupied) {
        printf("Room is already available! No check-out needed.\n");
        return;
    }

    rooms[roomNumber - 1].isOccupied = 0;
    strcpy(rooms[roomNumber - 1].guestName, "");  // Clear the guest name
    printf("Check-out successful! Have a great day!\n");
}

void showMenu() {
    printf("\n***** Welcome to the Hotel Management System *****\n");
    printf("1. Display Rooms\n");
    printf("2. Check-in\n");
    printf("3. Check-out\n");
    printf("4. Exit\n");
    printf("***********************************************\n");
}

int main() {
    initializeRooms();
    int choice;

    while (1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                printf("Thank you for using the Hotel Management System. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}