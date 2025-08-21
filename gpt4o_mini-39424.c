//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_LEN 50

typedef struct {
    int roomNumber;
    char occupantName[MAX_LEN];
    int daysBooked;
    double dailyRate;
    int isOccupied;
} Room;

Room rooms[MAX_ROOMS];
int totalRooms = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0; // Room is initially unoccupied
    }
}

void addRoom(double rate) {
    if (totalRooms < MAX_ROOMS) {
        rooms[totalRooms].dailyRate = rate;
        totalRooms++;
        printf("Room %d with daily rate %.2f has been added.\n", totalRooms, rate);
    } else {
        printf("Cannot add more rooms. Maximum limit reached.\n");
    }
}

void bookRoom(int roomNumber, char* name, int days) {
    if (roomNumber <= 0 || roomNumber > totalRooms) {
        printf("Invalid room number.\n");
        return;
    }

    Room* room = &rooms[roomNumber - 1];
    if (room->isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber);
    } else {
        room->isOccupied = 1;
        strcpy(room->occupantName, name);
        room->daysBooked = days;
        printf("Room %d has been booked by %s for %d days.\n", roomNumber, name, days);
    }
}

void checkoutRoom(int roomNumber) {
    if (roomNumber <= 0 || roomNumber > totalRooms) {
        printf("Invalid room number.\n");
        return;
    }

    Room* room = &rooms[roomNumber - 1];
    if (!room->isOccupied) {
        printf("Room %d is not occupied.\n", roomNumber);
    } else {
        double totalCharge = room->dailyRate * room->daysBooked;
        printf("Checkout successful for %s from Room %d. Total charge: %.2f\n",
                room->occupantName, roomNumber, totalCharge);
        room->isOccupied = 0; // Mark room as vacant
        room->daysBooked = 0;
        strcpy(room->occupantName, ""); // Clear occupant name
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < totalRooms; i++) {
        if (!rooms[i].isOccupied) {
            printf("Room %d - Daily Rate: %.2f\n", rooms[i].roomNumber, rooms[i].dailyRate);
        }
    }
}

void displayAllRooms() {
    printf("All Rooms:\n");
    for (int i = 0; i < totalRooms; i++) {
        printf("Room %d - Occupant: %s - Days Booked: %d - Daily Rate: %.2f - Status: %s\n",
               rooms[i].roomNumber,
               rooms[i].isOccupied ? rooms[i].occupantName : "Vacant",
               rooms[i].daysBooked,
               rooms[i].dailyRate,
               rooms[i].isOccupied ? "Occupied" : "Available");
    }
}

int main() {
    int choice, roomNum, days;
    char name[MAX_LEN];
    double rate;

    initializeRooms();

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Add Room\n2. Book Room\n3. Checkout Room\n4. Display Available Rooms\n5. Display All Rooms\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter daily rate for new room: ");
                scanf("%lf", &rate);
                addRoom(rate);
                break;
            case 2:
                printf("Enter room number to book: ");
                scanf("%d", &roomNum);
                printf("Enter occupant name: ");
                scanf(" %[^\n]", name); // Read full line with spaces
                printf("Enter number of days: ");
                scanf("%d", &days);
                bookRoom(roomNum, name, days);
                break;
            case 3:
                printf("Enter room number to checkout: ");
                scanf("%d", &roomNum);
                checkoutRoom(roomNum);
                break;
            case 4:
                displayAvailableRooms();
                break;
            case 5:
                displayAllRooms();
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}