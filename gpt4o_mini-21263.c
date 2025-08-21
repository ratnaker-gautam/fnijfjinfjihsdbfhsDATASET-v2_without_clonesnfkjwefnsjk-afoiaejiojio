//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char customerName[NAME_LENGTH];
    int isBooked; // 1 if booked, 0 if available
} Room;

Room hotelRooms[MAX_ROOMS];
int totalRooms = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isBooked = 0;
        strcpy(hotelRooms[i].customerName, "None");
    }
    totalRooms = 0;
}

void addRoom() {
    if (totalRooms < MAX_ROOMS) {
        hotelRooms[totalRooms].isBooked = 0;
        strcpy(hotelRooms[totalRooms].customerName, "None");
        totalRooms++;
        printf("Room %d has been added successfully!\n", totalRooms);
    } else {
        printf("All rooms are already registered!\n");
    }
}

void displayRooms() {
    printf("\n***** Room List *****\n");
    for (int i = 0; i < totalRooms; i++) {
        printf("Room Number: %d | Customer Name: %s | Status: %s\n",
               hotelRooms[i].roomNumber,
               hotelRooms[i].customerName,
               hotelRooms[i].isBooked ? "Booked" : "Available");
    }
    printf("***********************\n");
}

void bookRoom() {
    int roomNumber;
    char customer[NAME_LENGTH];

    printf("Enter Room Number to Book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > totalRooms) {
        printf("Invalid Room Number!\n");
        return;
    }

    if (hotelRooms[roomNumber - 1].isBooked) {
        printf("Room %d is already booked!\n", roomNumber);
    } else {
        printf("Enter Customer Name: ");
        scanf(" %[^\n]", customer); // Read string with spaces
        hotelRooms[roomNumber - 1].isBooked = 1;
        strcpy(hotelRooms[roomNumber - 1].customerName, customer);
        printf("Room %d has been successfully booked for %s!\n", roomNumber, customer);
    }
}

void cancelBooking() {
    int roomNumber;

    printf("Enter Room Number to Cancel Booking: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > totalRooms) {
        printf("Invalid Room Number!\n");
        return;
    }

    if (!hotelRooms[roomNumber - 1].isBooked) {
        printf("Room %d is not booked to cancel!\n", roomNumber);
    } else {
        hotelRooms[roomNumber - 1].isBooked = 0;
        strcpy(hotelRooms[roomNumber - 1].customerName, "None");
        printf("Booking for Room %d has been successfully canceled!\n", roomNumber);
    }
}

void menu() {
    int choice;
    do {
        printf("\n------ Hotel Management System ------\n");
        printf("1. Add Room\n");
        printf("2. Display Rooms\n");
        printf("3. Book Room\n");
        printf("4. Cancel Booking\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRoom(); break;
            case 2: displayRooms(); break;
            case 3: bookRoom(); break;
            case 4: cancelBooking(); break;
            case 5: printf("Exiting the system. Thank you!\n"); break;
            default: printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);
}

int main() {
    initializeRooms();
    menu();
    return 0;
}