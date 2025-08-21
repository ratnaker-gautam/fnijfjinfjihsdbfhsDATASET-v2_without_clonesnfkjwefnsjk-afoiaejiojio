//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int nightsStaying;
    float pricePerNight;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].guestName[0] = '\0';
        hotelRooms[i].nightsStaying = 0;
        hotelRooms[i].pricePerNight = 0.0f;
    }
}

int checkAvailability() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].guestName[0] == '\0') {
            return i; // Available room index
        }
    }
    return -1; // No available rooms
}

void bookRoom() {
    int roomIndex = checkAvailability();
    if (roomIndex == -1) {
        printf("Sorry, no rooms available.\n");
        return;
    }
    
    printf("Room Number: %d\n", hotelRooms[roomIndex].roomNumber);
    printf("Enter Guest Name: ");
    scanf(" %[^\n]", hotelRooms[roomIndex].guestName);
    printf("Enter Number of Nights: ");
    scanf("%d", &hotelRooms[roomIndex].nightsStaying);
    printf("Enter Price per Night: ");
    scanf("%f", &hotelRooms[roomIndex].pricePerNight);

    printf("Room booked successfully for %s.\n", hotelRooms[roomIndex].guestName);
}

void checkOut() {
    int roomNumber;
    printf("Enter Room Number for check-out: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotelRooms[roomNumber - 1].guestName[0] == '\0') {
        printf("Invalid room number or no guest in the room.\n");
        return;
    }

    printf("Checking out %s from room %d.\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
    hotelRooms[roomNumber - 1].guestName[0] = '\0'; // Clear guest name
    hotelRooms[roomNumber - 1].nightsStaying = 0; // Reset nights staying
    hotelRooms[roomNumber - 1].pricePerNight = 0.0f; // Reset price per night
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].guestName[0] == '\0') {
            printf("Room Number: %d - Status: Available\n", hotelRooms[i].roomNumber);
        } else {
            printf("Room Number: %d - Guest Name: %s, Nights: %d, Price per Night: %.2f\n", 
                hotelRooms[i].roomNumber, hotelRooms[i].guestName, 
                hotelRooms[i].nightsStaying, hotelRooms[i].pricePerNight);
        }
    }
}

void menu() {
    int choice;
    do {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Book Room\n");
        printf("2. Check-Out Room\n");
        printf("3. Display Rooms\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookRoom();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                displayRooms();
                break;
            case 4:
                printf("Exiting the hotel management system.\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    initializeRooms();
    menu();
    return 0;
}