//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 100

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int isAvailable;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isAvailable = 1; // All rooms are initially available
        strcpy(hotel[i].guestName, ""); // No guests initially
    }
}

void displayRooms() {
    printf("\nRoom Number\tGuest Name\tStatus\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isAvailable) {
            printf("%d\t\t%s\tAvailable\n", hotel[i].roomNumber, hotel[i].guestName);
        } else {
            printf("%d\t\t%s\tNot Available\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}

void checkInGuest() {
    int roomNumber;
    char guestName[MAX_NAME_LEN];

    printf("Enter room number for check-in: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel[roomNumber - 1].isAvailable) {
        printf("Room %d is already occupied!\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guestName); // Read string with spaces
    hotel[roomNumber - 1].isAvailable = 0;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    printf("Check-in successful for %s in room %d.\n", guestName, roomNumber);
}

void checkOutGuest() {
    int roomNumber;

    printf("Enter room number for check-out: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[roomNumber - 1].isAvailable) {
        printf("Room %d is already available!\n", roomNumber);
        return;
    }

    hotel[roomNumber - 1].isAvailable = 1;
    strcpy(hotel[roomNumber - 1].guestName, "");
    printf("Check-out successful for room %d.\n", roomNumber);
}

void findGuestByName() {
    char guestName[MAX_NAME_LEN];
    int found = 0;

    printf("Enter guest name to search: ");
    scanf(" %[^\n]", guestName);

    printf("\nRoom Number\tGuest Name\tStatus\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(hotel[i].guestName, guestName) == 0) {
            printf("%d\t\t%s\tNot Available\n", hotel[i].roomNumber, hotel[i].guestName);
            found = 1;
        }
    }
    if (!found) {
        printf("No guest found with name: %s\n", guestName);
    }
}

void displayMenu() {
    printf("\nHotel Management System Menu:\n");
    printf("1. Display Rooms\n");
    printf("2. Check-in Guest\n");
    printf("3. Check-out Guest\n");
    printf("4. Find Guest by Name\n");
    printf("5. Exit\n");
}

int main() {
    int choice;

    initializeRooms();

    do {
        displayMenu();
        printf("Select an option: ");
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
                findGuestByName();
                break;
            case 5:
                printf("Exiting the program. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 5);

    return 0;
}