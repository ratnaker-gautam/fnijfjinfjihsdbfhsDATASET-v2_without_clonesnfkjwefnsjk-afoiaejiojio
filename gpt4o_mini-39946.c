//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 100

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    char guestEmail[EMAIL_LENGTH];
    int isBooked;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0;
        strcpy(hotel[i].guestName, "");
        strcpy(hotel[i].guestEmail, "");
    }
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room No\t\tStatus\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked == 0) {
            printf("%d\t\tAvailable\n", hotel[i].roomNumber);
        } else {
            printf("%d\t\tBooked by %s\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isBooked) {
        printf("Invalid room number or room is already booked.\n");
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", name);  // Read string with spaces
    printf("Enter guest email: ");
    scanf("%s", email);
    strcpy(hotel[roomNumber - 1].guestName, name);
    strcpy(hotel[roomNumber - 1].guestEmail, email);
    hotel[roomNumber - 1].isBooked = 1;

    printf("Room %d booked successfully for %s.\n", roomNumber, name);
}

void cancelRoom() {
    int roomNumber;

    printf("Enter room number to cancel booking: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isBooked) {
        printf("Invalid room number or room is not booked.\n");
        return;
    }

    hotel[roomNumber - 1].isBooked = 0;
    strcpy(hotel[roomNumber - 1].guestName, "");
    strcpy(hotel[roomNumber - 1].guestEmail, "");

    printf("Booking for room %d cancelled successfully.\n", roomNumber);
}

void searchBooking() {
    char name[NAME_LENGTH];
    printf("Enter guest name to search booking: ");
    scanf(" %[^\n]", name);

    int found = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked && strcmp(hotel[i].guestName, name) == 0) {
            printf("Room %d is booked by %s (Email: %s)\n", hotel[i].roomNumber, hotel[i].guestName, hotel[i].guestEmail);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No booking found for %s.\n", name);
    }
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Display Rooms\n");
    printf("2. Book Room\n");
    printf("3. Cancel Room\n");
    printf("4. Search Booking\n");
    printf("5. Exit\n");
}

int main() {
    int choice;
    initializeRooms();

    while (1) {
        displayMenu();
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
                cancelRoom();
                break;
            case 4:
                searchBooking();
                break;
            case 5:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}