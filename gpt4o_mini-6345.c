//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int nights;
    double pricePerNight;
    int isOccupied;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0;  // No room is occupied at the start
        rooms[i].pricePerNight = 100.00; // Default price
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    printf("| Room Number | Guest Name       | Nights | Price per Night | Status      |\n");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].isOccupied) {
            printf("| %-11d | %-16s | %-6d | $%-14.2f | Available   |\n",
                   rooms[i].roomNumber, "N/A", 0, rooms[i].pricePerNight);
        }
    }
}

void checkInGuest() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int nights;

    printf("\nEnter Room Number (1 - %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for zero-indexed array

    if(roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if (rooms[roomNumber].isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber + 1);
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]s", guestName);
    
    printf("Enter Number of Nights: ");
    scanf("%d", &nights);

    rooms[roomNumber].isOccupied = 1;
    strcpy(rooms[roomNumber].guestName, guestName);
    rooms[roomNumber].nights = nights;

    printf("Check-in successful for %s in Room %d for %d nights.\n",
           guestName, roomNumber + 1, nights);
}

void checkOutGuest() {
    int roomNumber;

    printf("\nEnter Room Number to Check-Out (1 - %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for zero-indexed array

    if(roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if (!rooms[roomNumber].isOccupied) {
        printf("Room %d is not occupied.\n", roomNumber + 1);
        return;
    }

    double totalBill = rooms[roomNumber].nights * rooms[roomNumber].pricePerNight;
    printf("Total Bill for %s in Room %d: $%.2f\n", rooms[roomNumber].guestName, roomNumber + 1, totalBill);
    
    rooms[roomNumber].isOccupied = 0;  // Mark room as available
    strcpy(rooms[roomNumber].guestName, ""); // Reset guest name
    rooms[roomNumber].nights = 0; // Reset nights
    
    printf("Check-out successful for Room %d.\n", roomNumber + 1);
}

void displayRoomDetails() {
    int roomNumber;

    printf("\nEnter Room Number to View Details (1 - %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for zero-indexed array

    if(roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if (rooms[roomNumber].isOccupied) {
        printf("Room Number: %d\n", rooms[roomNumber].roomNumber);
        printf("Guest Name: %s\n", rooms[roomNumber].guestName);
        printf("Nights Stayed: %d\n", rooms[roomNumber].nights);
        printf("Price per Night: $%.2f\n", rooms[roomNumber].pricePerNight);
    } else {
        printf("Room %d is available and not occupied.\n", roomNumber + 1);
    }
}

int main() {
    int choice;
    initializeRooms();

    do {
        printf("\nHotel Management System\n");
        printf("1. View Available Rooms\n");
        printf("2. Check-In Guest\n");
        printf("3. Check-Out Guest\n");
        printf("4. View Room Details\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                checkInGuest();
                break;
            case 3:
                checkOutGuest();
                break;
            case 4:
                displayRoomDetails();
                break;
            case 5:
                printf("Exiting the Hotel Management System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }

    } while (choice != 5);

    return 0;
}