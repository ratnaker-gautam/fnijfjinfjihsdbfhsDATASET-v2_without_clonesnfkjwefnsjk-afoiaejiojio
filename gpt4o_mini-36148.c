//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 50

typedef struct {
    int roomNumber;
    char guestName[50];
    int nights;
    float pricePerNight;
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0; // Not occupied initially
        hotel[i].pricePerNight = 100.0; // Example price
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room Number\tPrice per Night\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isOccupied) {
            printf("%d\t\t%.2f\n", hotel[i].roomNumber, hotel[i].pricePerNight);
        }
    }
}

void checkIn() {
    int roomNumber, nights;
    char guestName[50];
    
    printf("Enter room number to check-in: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is already occupied.\n");
        return;
    }
    
    printf("Enter guest name: ");
    scanf(" %[^\n]", guestName);
    
    printf("Enter number of nights: ");
    scanf("%d", &nights);
    
    hotel[roomNumber - 1].isOccupied = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    hotel[roomNumber - 1].nights = nights;
    
    printf("Check-in successful for %s in room %d for %d nights.\n", hotel[roomNumber - 1].guestName, roomNumber, nights);
}

void checkOut() {
    int roomNumber;

    printf("Enter room number to check-out: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is already vacant.\n");
        return;
    }
    
    float totalBill = hotel[roomNumber - 1].nights * hotel[roomNumber - 1].pricePerNight;
    printf("Check-out successful for %s. Total bill: %.2f\n", hotel[roomNumber - 1].guestName, totalBill);
    
    hotel[roomNumber - 1].isOccupied = 0; // Room is now vacant
    strcpy(hotel[roomNumber - 1].guestName, "");
    hotel[roomNumber - 1].nights = 0;
}

void displayGuestList() {
    printf("\nCurrent Guests:\n");
    printf("Room Number\tGuest Name\tNights\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("%d\t\t%s\t\t%d\n", hotel[i].roomNumber, hotel[i].guestName, hotel[i].nights);
        }
    }
}

void menu() {
    int choice;
    do {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Available Rooms\n");
        printf("2. Check-In\n");
        printf("3. Check-Out\n");
        printf("4. Display Guest List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                displayGuestList();
                break;
            case 5:
                printf("Exiting the system...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);
}

int main() {
    initializeRooms();
    menu();
    return 0;
}