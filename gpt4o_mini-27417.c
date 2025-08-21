//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int nights;
    double pricePerNight;
    int isOccupied;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; ++i){
        hotelRooms[i].roomNumber = i + 101; // Rooms numbered from 101 to 200
        hotelRooms[i].isOccupied = 0; // Initially all rooms are unoccupied
        hotelRooms[i].pricePerNight = 100.00; // Default price for simplicity
    }
}

void bookRoom() {
    int roomNumber;
    char name[MAX_NAME_LEN];
    int nights;

    printf("Enter Room Number (101 - 200): ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 101 || roomNumber > 200 || hotelRooms[roomNumber - 101].isOccupied) {
        printf("Room is not available!\n");
        return;
    }
    
    printf("Enter Guest Name: ");
    scanf(" %[^\n]", name);  // Read string with spaces
    printf("Enter number of nights: ");
    scanf("%d", &nights);

    hotelRooms[roomNumber - 101].isOccupied = 1;
    strncpy(hotelRooms[roomNumber - 101].guestName, name, MAX_NAME_LEN);
    hotelRooms[roomNumber - 101].nights = nights;

    printf("Room %d booked successfully for %s for %d nights.\n",
           roomNumber, name, nights);
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter Room Number to checkout (101 - 200): ");
    scanf("%d", &roomNumber);

    if (roomNumber < 101 || roomNumber > 200 || !hotelRooms[roomNumber - 101].isOccupied) {
        printf("Room is not occupied or invalid!\n");
        return;
    }
    
    int index = roomNumber - 101;
    double totalCost = hotelRooms[index].nights * hotelRooms[index].pricePerNight;

    printf("Checking out %s from Room %d. Total Cost: $%.2f\n", 
           hotelRooms[index].guestName, roomNumber, totalCost);

    hotelRooms[index].isOccupied = 0; // Mark room as available again
    memset(hotelRooms[index].guestName, 0, sizeof(hotelRooms[index].guestName));
    hotelRooms[index].nights = 0; // Reset nights
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; ++i) {
        if (!hotelRooms[i].isOccupied) {
            printf("Room %d - $%.2f per night\n", hotelRooms[i].roomNumber, hotelRooms[i].pricePerNight);
        }
    }
}

void viewCurrentOccupants() {
    printf("Current Occupants:\n");
    for (int i = 0; i < MAX_ROOMS; ++i) {
        if (hotelRooms[i].isOccupied) {
            printf("Room %d - Guest: %s, Nights: %d\n", 
                   hotelRooms[i].roomNumber, hotelRooms[i].guestName, hotelRooms[i].nights);
        }
    }
}

int main() {
    initializeRooms();
    int choice;

    while (1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Book a Room\n");
        printf("2. Checkout Room\n");
        printf("3. Display Available Rooms\n");
        printf("4. View Current Occupants\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookRoom();
                break;
            case 2:
                checkoutRoom();
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                viewCurrentOccupants();
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}