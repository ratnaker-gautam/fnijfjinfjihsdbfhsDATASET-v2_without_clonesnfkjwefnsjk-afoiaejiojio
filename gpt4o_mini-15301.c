//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isBooked;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0;
        strcpy(hotel[i].guestName, "N/A");
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked == 0) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
}

void bookRoom() {
    displayAvailableRooms();
    
    int roomNum;
    printf("\nEnter room number to book: ");
    scanf("%d", &roomNum);

    if (roomNum < 1 || roomNum > MAX_ROOMS || hotel[roomNum-1].isBooked == 1) {
        printf("Sorry, room %d is not available or does not exist.\n", roomNum);
    } else {
        char name[NAME_LENGTH];
        printf("Enter guest name: ");
        scanf("%s", name);
        hotel[roomNum - 1].isBooked = 1;
        strcpy(hotel[roomNum - 1].guestName, name);
        printf("Room %d has been successfully booked for %s! 🎉\n", roomNum, name);
    }
}

void checkOut() {
    int roomNum;
    printf("Enter room number to check out: ");
    scanf("%d", &roomNum);

    if (roomNum < 1 || roomNum > MAX_ROOMS || hotel[roomNum-1].isBooked == 0) {
        printf("Room %d is not currently booked or does not exist.\n", roomNum);
    } else {
        hotel[roomNum - 1].isBooked = 0;
        strcpy(hotel[roomNum - 1].guestName, "N/A");
        printf("Guest has checked out from room %d. Thank you for staying with us! 😊\n", roomNum);
    }
}

void displayHotelInformation() {
    printf("\n**** Welcome to Our Happy Hotel! ****\n");
    printf("Here is the room booking status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room Number: %d, Status: %s\n", 
               hotel[i].roomNumber, 
               hotel[i].isBooked ? "Booked" : "Available");
    }
    printf("***************************************\n");
}

int main() {
    initializeRooms();
    int choice;

    while (1) {
        printf("\n--- Happy Hotel Management System ---\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Check-Out\n");
        printf("4. Display Hotel Information\n");
        printf("5. Exit\n");
        printf("Please choose an option (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                displayHotelInformation();
                break;
            case 5:
                printf("Thank you for using the Happy Hotel Management System! Have a great day! 🌈\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again! 🙁\n");
        }
    }

    return 0;
}