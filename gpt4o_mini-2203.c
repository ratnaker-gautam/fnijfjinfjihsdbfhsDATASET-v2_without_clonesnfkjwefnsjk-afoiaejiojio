//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define ROOM_TYPE_COUNT 3

typedef struct {
    int roomNumber;
    char roomType[20];
    int isBooked;
    double price;
} Room;

Room rooms[MAX_ROOMS];
int roomCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0;
        if (i < MAX_ROOMS / 3) {
            strcpy(rooms[i].roomType, "Single");
            rooms[i].price = 100.0;
        } else if (i < 2 * MAX_ROOMS / 3) {
            strcpy(rooms[i].roomType, "Double");
            rooms[i].price = 150.0;
        } else {
            strcpy(rooms[i].roomType, "Suite");
            rooms[i].price = 250.0;
        }
    }
    roomCount = MAX_ROOMS;
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < roomCount; i++) {
        if (!rooms[i].isBooked) {
            printf("Room Number: %d, Type: %s, Price: $%.2f\n", rooms[i].roomNumber, rooms[i].roomType, rooms[i].price);
        }
    }
}

void bookRoom() {
    int roomNumber;
    printf("Enter the room number you want to book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > roomCount || rooms[roomNumber - 1].isBooked) {
        printf("Invalid room number or room is already booked.\n");
        return;
    }
    
    rooms[roomNumber - 1].isBooked = 1;
    printf("Room %d has been successfully booked.\n", roomNumber);
}

void viewStatistics() {
    int bookedCount = 0;
    double totalRevenue = 0.0;

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].isBooked) {
            bookedCount++;
            totalRevenue += rooms[i].price;
        }
    }

    printf("\n---- Booking Statistics ----\n");
    printf("Total Rooms: %d\n", roomCount);
    printf("Booked Rooms: %d\n", bookedCount);
    printf("Available Rooms: %d\n", roomCount - bookedCount);
    printf("Total Revenue: $%.2f\n", totalRevenue);
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. View Booking Statistics\n");
    printf("4. Exit\n");
}

int main() {
    int choice;

    initializeRooms();

    while (1) {
        displayMenu();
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
                viewStatistics();
                break;
            case 4:
                printf("Exiting the Hotel Management System.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}