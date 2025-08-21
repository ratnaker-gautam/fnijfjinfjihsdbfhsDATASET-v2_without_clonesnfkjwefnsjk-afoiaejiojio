//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char customerName[NAME_LENGTH];
    int isBooked; // 1 for booked, 0 for available
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1; // Room numbers from 1 to MAX_ROOMS
        hotel[i].isBooked = 0;       // Initially, all rooms are available
    }
}

void showAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked == 0) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char customerName[NAME_LENGTH];

    printf("\nEnter Room Number to Book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if (hotel[roomNumber - 1].isBooked) {
        printf("Room %d is already booked!\n", roomNumber);
        return;
    }

    printf("Enter Customer Name: ");
    getchar(); // Consume newline character
    fgets(customerName, NAME_LENGTH, stdin);
    customerName[strcspn(customerName, "\n")] = 0; // Remove trailing newline

    hotel[roomNumber - 1].isBooked = 1;
    strcpy(hotel[roomNumber - 1].customerName, customerName);
    
    printf("Room %d successfully booked for %s.\n", roomNumber, customerName);
}

void showReservations() {
    printf("\nCurrent Reservations:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked) {
            printf("Room Number: %d, Customer Name: %s\n", hotel[i].roomNumber, hotel[i].customerName);
        }
    }
}

void cancelReservation() {
    int roomNumber;

    printf("\nEnter Room Number to Cancel: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }

    if (!hotel[roomNumber - 1].isBooked) {
        printf("Room %d is not booked!\n", roomNumber);
        return;
    }

    hotel[roomNumber - 1].isBooked = 0;
    hotel[roomNumber - 1].customerName[0] = '\0'; // Clear the customer name
    
    printf("Room %d reservation canceled.\n", roomNumber);
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Show Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Show Current Reservations\n");
    printf("4. Cancel Reservation\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    
    initializeRooms();
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: showAvailableRooms(); break;
            case 2: bookRoom(); break;
            case 3: showReservations(); break;
            case 4: cancelReservation(); break;
            case 5: printf("Exiting the system. Goodbye!\n"); exit(0);
            default: printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}