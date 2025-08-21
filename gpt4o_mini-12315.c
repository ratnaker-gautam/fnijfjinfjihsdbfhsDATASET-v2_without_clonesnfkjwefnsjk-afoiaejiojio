//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_ROOMS 10
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char customerName[NAME_LENGTH];
    int isBooked;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0;
        strcpy(hotel[i].customerName, "");
    }
}

void addCustomer() {
    int roomNumber;
    char customerName[NAME_LENGTH];

    printf("Enter room number (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjusting index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (hotel[roomNumber].isBooked) {
        printf("Room %d is already booked.\n", roomNumber + 1);
        return;
    }

    printf("Enter customer name: ");
    scanf(" %[^\n]", customerName); // Read string with spaces

    hotel[roomNumber].isBooked = 1;
    strcpy(hotel[roomNumber].customerName, customerName);
    printf("Customer '%s' has been added to room %d.\n", hotel[roomNumber].customerName, hotel[roomNumber].roomNumber);
}

void displayCustomers() {
    printf("Room Number\tCustomer Name\n");
    printf("-----------\t--------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked) {
            printf("%d\t\t%s\n", hotel[i].roomNumber, hotel[i].customerName);
        } else {
            printf("%d\t\tVacant\n", hotel[i].roomNumber);
        }
    }
}

void checkRoomAvailability() {
    printf("Room Number\tAvailability\n");
    printf("-----------\t------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked) {
            printf("%d\t\tBooked\n", hotel[i].roomNumber);
        } else {
            printf("%d\t\tAvailable\n", hotel[i].roomNumber);
        }
    }
}

void menu() {
    int choice;

    do {
        printf("\nHotel Management System\n");
        printf("1. Add Customer\n");
        printf("2. Display Customers\n");
        printf("3. Check Room Availability\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                addCustomer(); 
                break;
            case 2: 
                displayCustomers(); 
                break;
            case 3: 
                checkRoomAvailability(); 
                break;
            case 4: 
                printf("Exiting the system. Thank you!\n");
                break;
            default: 
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    initializeRooms();
    menu();
    return 0;
}