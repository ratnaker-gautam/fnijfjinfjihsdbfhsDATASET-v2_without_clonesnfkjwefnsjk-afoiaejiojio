//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define ROOM_TYPES 3

typedef struct {
    int roomNumber;
    int type; // 0: Single, 1: Double, 2: Suite
    int isBooked;
    float price;
} Room;

typedef struct {
    char name[50];
    int roomNumber;
    int duration; // in days
} Booking;

Room rooms[MAX_ROOMS];
Booking bookings[MAX_ROOMS];
int totalRooms = 0;
int totalBookings = 0;

float roomPrices[ROOM_TYPES] = {100.0, 150.0, 300.0};

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].type = rand() % ROOM_TYPES;
        rooms[i].isBooked = 0;
        rooms[i].price = roomPrices[rooms[i].type];
    }
    totalRooms = MAX_ROOMS;
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room Number\tType\tPrice\tStatus\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < totalRooms; i++) {
        if (!rooms[i].isBooked) {
            printf("%d\t\t%d\t%.2f\tAvailable\n", rooms[i].roomNumber, rooms[i].type, rooms[i].price);
        } else {
            printf("%d\t\t%d\t%.2f\tBooked\n", rooms[i].roomNumber, rooms[i].type, rooms[i].price);
        }
    }
}

void bookRoom() {
    char customerName[50];
    int roomNum, duration;

    printf("\nEnter your name: ");
    scanf("%s", customerName);
    printf("Enter room number to book: ");
    scanf("%d", &roomNum);
    printf("Enter duration of stay (in days): ");
    scanf("%d", &duration);

    if (roomNum < 1 || roomNum > totalRooms || rooms[roomNum - 1].isBooked) {
        printf("Invalid room number or room is already booked.\n");
    } else {
        rooms[roomNum - 1].isBooked = 1;
        bookings[totalBookings].roomNumber = roomNum;
        bookings[totalBookings].duration = duration;
        strcpy(bookings[totalBookings].name, customerName);
        totalBookings++;

        float totalCost = rooms[roomNum - 1].price * duration;
        printf("\nRoom booked successfully!\n");
        printf("Customer Name: %s\nRoom Number: %d\nTotal Cost: %.2f\n", customerName, roomNum, totalCost);
    }
}

void checkout() {
    int roomNum;
    printf("\nEnter room number to checkout: ");
    scanf("%d", &roomNum);

    if (roomNum < 1 || roomNum > totalRooms || !rooms[roomNum - 1].isBooked) {
        printf("Invalid room number or room is not booked.\n");
    } else {
        rooms[roomNum - 1].isBooked = 0;
        printf("Room %d has been checked out successfully!\n", roomNum);
    }
}

void displayBookings() {
    printf("\nCurrent Bookings:\n");
    printf("Customer Name\tRoom Number\tDuration (Days)\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < totalBookings; i++) {
        printf("%s\t\t%d\t\t%d\n", bookings[i].name, bookings[i].roomNumber, bookings[i].duration);
    }
}

int main() {
    int choice;

    initializeRooms();

    do {
        printf("\nHotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Checkout a Room\n");
        printf("4. Display Current Bookings\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkout();
                break;
            case 4:
                displayBookings();
                break;
            case 5:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please enter a valid option.\n");
        }
    } while (choice != 5);

    return 0;
}