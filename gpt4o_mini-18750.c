//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char customerName[NAME_LENGTH];
    int checkInDay;
    int checkInMonth;
    int checkInYear;
    int checkOutDay;
    int checkOutMonth;
    int checkOutYear;
    int isBooked;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0;
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].isBooked) {
            printf("Room Number: %d\n", rooms[i].roomNumber);
        }
    }
}

int bookRoom(int roomNumber, const char* customerName, int checkInDay, int checkInMonth, int checkInYear, int checkOutDay, int checkOutMonth, int checkOutYear) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return 0;
    }
    
    if (rooms[roomNumber - 1].isBooked) {
        printf("Room %d is already booked.\n", roomNumber);
        return 0;
    }

    rooms[roomNumber - 1].isBooked = 1;
    strcpy(rooms[roomNumber - 1].customerName, customerName);
    rooms[roomNumber - 1].checkInDay = checkInDay;
    rooms[roomNumber - 1].checkInMonth = checkInMonth;
    rooms[roomNumber - 1].checkInYear = checkInYear;
    rooms[roomNumber - 1].checkOutDay = checkOutDay;
    rooms[roomNumber - 1].checkOutMonth = checkOutMonth;
    rooms[roomNumber - 1].checkOutYear = checkOutYear;

    printf("Room %d successfully booked for %s.\n", roomNumber, customerName);
    return 1;
}

void generateBill(int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].isBooked) {
        printf("Room not found or not booked.\n");
        return;
    }
    
    Room room = rooms[roomNumber - 1];
    printf("\nBilling Details for Room %d\n", room.roomNumber);
    printf("Customer Name: %s\n", room.customerName);
    printf("Check-In Date: %02d/%02d/%04d\n", room.checkInDay, room.checkInMonth, room.checkInYear);
    printf("Check-Out Date: %02d/%02d/%04d\n", room.checkOutDay, room.checkOutMonth, room.checkOutYear);
    
    // Placeholder for calculating charges
    int stayDays = (room.checkOutYear - room.checkInYear) * 365 + (room.checkOutMonth - room.checkInMonth) * 30 + (room.checkOutDay - room.checkInDay);
    float charges = stayDays * 100.0; // Assuming $100 per day
    printf("Total Charges: $%.2f\n", charges);
}

void checkOut(int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].isBooked) {
        printf("Room not found or not booked.\n");
        return;
    }

    rooms[roomNumber - 1].isBooked = 0;
    printf("Room %d has been checked out. Thank you!\n", roomNumber);
}

int main() {
    int option, roomNumber;
    char customerName[NAME_LENGTH];
    int checkInDay, checkInMonth, checkInYear, checkOutDay, checkOutMonth, checkOutYear;

    initializeRooms();

    while (1) {
        printf("\nWelcome to the Hotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book Room\n");
        printf("3. Generate Bill\n");
        printf("4. Check-Out\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                printf("Enter Room Number: ");
                scanf("%d", &roomNumber);
                printf("Enter Customer Name: ");
                scanf(" %[^\n]s", customerName);
                printf("Enter Check-In Date (DD MM YYYY): ");
                scanf("%d %d %d", &checkInDay, &checkInMonth, &checkInYear);
                printf("Enter Check-Out Date (DD MM YYYY): ");
                scanf("%d %d %d", &checkOutDay, &checkOutMonth, &checkOutYear);
                bookRoom(roomNumber, customerName, checkInDay, checkInMonth, checkInYear, checkOutDay, checkOutMonth, checkOutYear);
                break;
            case 3:
                printf("Enter Room Number to Generate Bill: ");
                scanf("%d", &roomNumber);
                generateBill(roomNumber);
                break;
            case 4:
                printf("Enter Room Number to Check-Out: ");
                scanf("%d", &roomNumber);
                checkOut(roomNumber);
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
    
    return 0;
}