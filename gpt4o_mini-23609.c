//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 100

// Structure to store room information
typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[50];
} Room;

// Structure to manage the hotel
typedef struct {
    Room rooms[MAX_ROOMS];
    int totalRooms;
} Hotel;

void initializeHotel(Hotel *hotel, int totalRooms) {
    hotel->totalRooms = totalRooms;
    for (int i = 0; i < totalRooms; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isBooked = 0;
        strcpy(hotel->rooms[i].guestName, ""); // Initialize guest name as an empty string
    }
    printf("Welcome to the Hotel Management System! We have %d rooms ready for you!\n", totalRooms);
}

void displayAvailableRooms(Hotel *hotel) {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (!hotel->rooms[i].isBooked) {
            printf("Room %d - Available\n", hotel->rooms[i].roomNumber);
        }
    }
}

void bookRoom(Hotel *hotel) {
    int roomNumber;
    char guestName[50];

    printf("Enter Room Number to Book: ");
    scanf("%d", &roomNumber);
    printf("Enter Guest Name: ");
    scanf("%s", guestName);

    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel->rooms[roomNumber - 1].isBooked) {
        printf("Sorry! Room %d is already booked.\n", roomNumber);
        return;
    }

    hotel->rooms[roomNumber - 1].isBooked = 1;
    strcpy(hotel->rooms[roomNumber - 1].guestName, guestName);
    printf("Congratulations! Room %d has been successfully booked for %s.\n", roomNumber, guestName);
}

void displayBookedRooms(Hotel *hotel) {
    printf("\nBooked Rooms:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].isBooked) {
            printf("Room %d - Booked by %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].guestName);
        }
    }
}

void menu() {
    printf("\n--- Hotel Management System Menu ---\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Display All Booked Rooms\n");
    printf("4. Exit\n");
    printf("-----------------------------------\n");
}

int main() {
    Hotel hotel;
    initializeHotel(&hotel, MAX_ROOMS);

    int choice;
    while (1) {
        menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms(&hotel);
                break;
            case 2:
                bookRoom(&hotel);
                break;
            case 3:
                displayBookedRooms(&hotel);
                break;
            case 4:
                printf("Thank you for using the Hotel Management System! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}