//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char customerName[NAME_LENGTH];
    int nights;
    double pricePerNight;
    int isBooked;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms();
void displayRooms();
void bookRoom();
void checkoutRoom();
void displayMenu();

int main() {
    initializeRooms();
    int option;
    
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &option);
        switch (option) {
            case 1:
                displayRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkoutRoom();
                break;
            case 4:
                printf("Exiting the Hotel Management System.\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (option != 4);
    
    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0; // Room is initially available
        rooms[i].pricePerNight = 100.0; // Set price for all rooms
        strcpy(rooms[i].customerName, ""); // No customer at the beginning
        rooms[i].nights = 0; // No nights booked
    }
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    printf("====================================================\n");
    printf("Room Number\tCustomer Name\tNights\tPrice Per Night\n");
    printf("====================================================\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].isBooked) {
            printf("%d\t\t%-15s\t%d\t%.2f\n", rooms[i].roomNumber, "Available", 0, rooms[i].pricePerNight);
        } else {
            printf("%d\t\t%-15s\t%d\t%.2f\n", rooms[i].roomNumber, rooms[i].customerName, rooms[i].nights, rooms[i].pricePerNight);
        }
    }
    printf("====================================================\n");
}

void bookRoom() {
    int roomNumber, nights;
    char customerName[NAME_LENGTH];

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    
    if (rooms[roomNumber - 1].isBooked) {
        printf("Room %d is already booked.\n", roomNumber);
        return;
    }
    
    printf("Enter customer name: ");
    scanf(" %[^\n]s", customerName); // Read string with spaces
    printf("Enter number of nights: ");
    scanf("%d", &nights);

    rooms[roomNumber - 1].isBooked = 1;
    strcpy(rooms[roomNumber - 1].customerName, customerName);
    rooms[roomNumber - 1].nights = nights;

    printf("Room %d booked successfully for %s for %d nights.\n", roomNumber, customerName, nights);
}

void checkoutRoom() {
    int roomNumber;
    printf("Enter room number to checkout: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].isBooked) {
        printf("Room %d is not booked or invalid.\n", roomNumber);
        return;
    }
    
    double totalAmount = rooms[roomNumber - 1].nights * rooms[roomNumber - 1].pricePerNight;
    printf("Checkout successful. Total amount for Room %d is: %.2f\n", roomNumber, totalAmount);
    rooms[roomNumber - 1].isBooked = 0; // Mark room as available
    strcpy(rooms[roomNumber - 1].customerName, ""); // Clear customer name
    rooms[roomNumber - 1].nights = 0; // Reset nights
}

void displayMenu() {
    printf("\nHotel Management System Menu:\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book Room\n");
    printf("3. Checkout Room\n");
    printf("4. Exit\n");
}