//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROOMS 100

typedef struct {
    int roomNumber;
    char bedType[20];
    bool isBooked;
} Room;

Room hotel[MAX_ROOMS];
int totalRooms = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        strcpy(hotel[i].bedType, (i % 2 == 0) ? "King" : "Queen"); // Alternate bed types
        hotel[i].isBooked = false;
    }
    totalRooms = MAX_ROOMS;
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room Number\tBed Type\n");
    for (int i = 0; i < totalRooms; i++) {
        if (!hotel[i].isBooked) {
            printf("%d\t\t%s\n", hotel[i].roomNumber, hotel[i].bedType);
        }
    }
}

void bookRoom() {
    int roomNumber;
    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[roomNumber - 1].isBooked) {
        printf("Room %d is already booked!\n", roomNumber);
    } else {
        hotel[roomNumber - 1].isBooked = true;
        printf("Room %d has been successfully booked!\n", roomNumber);
    }
}

void checkOut() {
    int roomNumber;
    printf("Enter room number to check out: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel[roomNumber - 1].isBooked) {
        printf("Room %d is not booked!\n", roomNumber);
    } else {
        hotel[roomNumber - 1].isBooked = false;
        printf("Room %d has been successfully checked out!\n", roomNumber);
    }
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Check Out of a Room\n");
    printf("4. Exit\n");
    printf("------------------------------\n");
}

int main() {
    initializeRooms();
    
    int choice;
    while (true) {
        displayMenu();
        printf("Enter your choice: ");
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
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}