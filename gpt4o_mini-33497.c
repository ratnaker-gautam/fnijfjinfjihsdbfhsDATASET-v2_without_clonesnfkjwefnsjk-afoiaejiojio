//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    char guestEmail[MAX_EMAIL_LENGTH];
    int isOccupied;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;  // Room numbers start from 1
        hotelRooms[i].isOccupied = 0;      // No room is occupied initially
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotelRooms[i].isOccupied) {
            printf("Room %d\n", hotelRooms[i].roomNumber);
        }
    }
}

void checkInGuest() {
    int roomNumber;
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];

    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotelRooms[roomNumber - 1].isOccupied) {
        printf("Invalid Room Number or Room is Already Occupied!\n");
        return;
    }

    printf("Enter Guest Name: ");
    getchar(); // To consume newline character
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character from string

    printf("Enter Guest Email: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = 0; // Remove newline character from string

    hotelRooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotelRooms[roomNumber - 1].guestName, name);
    strcpy(hotelRooms[roomNumber - 1].guestEmail, email);

    printf("Checked in %s to Room %d\n", name, roomNumber);
}

void checkOutGuest() {
    int roomNumber;

    printf("Enter Room Number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotelRooms[roomNumber - 1].isOccupied) {
        printf("Invalid Room Number or Room is Not Occupied!\n");
        return;
    }

    printf("Checked out %s from Room %d\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
    hotelRooms[roomNumber - 1].isOccupied = 0;
    hotelRooms[roomNumber - 1].guestName[0] = '\0'; // Clear guest name
    hotelRooms[roomNumber - 1].guestEmail[0] = '\0'; // Clear guest email
}

void displayOccupiedRooms() {
    printf("\nOccupied Rooms:\n");
    int found = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isOccupied) {
            printf("Room %d - Guest: %s, Email: %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName, hotelRooms[i].guestEmail);
            found = 1;
        }
    }
    if (!found) {
        printf("No rooms are currently occupied.\n");
    }
}

void displayMenu() {
    printf("\nHotel Management System\n");
    printf("1. Check-In Guest\n");
    printf("2. Check-Out Guest\n");
    printf("3. Display Available Rooms\n");
    printf("4. Display Occupied Rooms\n");
    printf("5. Exit\n");
}

int main() {
    int choice;
    initializeRooms();

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                checkInGuest();
                break;
            case 2:
                checkOutGuest();
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                displayOccupiedRooms();
                break;
            case 5:
                printf("Exiting the system. Have a great day!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);

    return 0;
}