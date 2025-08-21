//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100
#define ROOM_TYPE_COUNT 3

typedef struct {
    int roomNumber;
    char roomType[20];
    float price;
    int booked; // 1 if booked, 0 if available
} Room;

typedef struct {
    int customerId;
    char name[100];
    int roomNumber;
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int roomCount = 0;
int customerCount = 0;

void initializeRooms() {
    strcpy(rooms[0].roomType, "Single");
    rooms[0].roomNumber = 101;
    rooms[0].price = 50.00;
    rooms[0].booked = 0;

    strcpy(rooms[1].roomType, "Double");
    rooms[1].roomNumber = 102;
    rooms[1].price = 75.00;
    rooms[1].booked = 0;

    strcpy(rooms[2].roomType, "Suite");
    rooms[2].roomNumber = 103;
    rooms[2].price = 150.00;
    rooms[2].booked = 0;

    roomCount = 3;
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    printf("Room Number | Room Type | Price | Status\n");
    printf("------------------------------------------\n");
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].booked == 0) {
            printf("%11d | %9s | %.2f | Available\n", rooms[i].roomNumber, rooms[i].roomType, rooms[i].price);
        }
    }
}

void bookRoom() {
    int roomNumber, customerId;
    char customerName[100];
    
    displayAvailableRooms();
    printf("Enter Room Number to book: ");
    scanf("%d", &roomNumber);
    
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNumber && rooms[i].booked == 0) {
            printf("Enter Customer ID: ");
            scanf("%d", &customerId);
            printf("Enter Customer Name: ");
            scanf(" %[^\n]", customerName);
            
            rooms[i].booked = 1;  // Mark room as booked
            customers[customerCount].customerId = customerId;
            strcpy(customers[customerCount].name, customerName);
            customers[customerCount].roomNumber = roomNumber;
            customerCount++;
            
            printf("Room %d has been successfully booked for %s (ID: %d).\n", roomNumber, customerName, customerId);
            return;
        }
    }
    printf("Room not available or does not exist.\n");
}

void displayCustomers() {
    printf("Customer List:\n");
    printf("Customer ID | Name                   | Room Number\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < customerCount; i++) {
        printf("%12d | %21s | %11d\n", customers[i].customerId, customers[i].name, customers[i].roomNumber);
    }
}

void checkOut() {
    int roomNumber;
    printf("Enter Room Number to check-out: ");
    scanf("%d", &roomNumber);
    
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNumber && rooms[i].booked == 1) {
            rooms[i].booked = 0; // Mark room as available
            
            // Find and remove customer
            for (int j = 0; j < customerCount; j++) {
                if (customers[j].roomNumber == roomNumber) {
                    printf("Customer %s (ID: %d) has checked out from Room %d.\n", customers[j].name, customers[j].customerId, roomNumber);
                    for (int k = j; k < customerCount - 1; k++) {
                        customers[k] = customers[k + 1]; // Shift customers array
                    }
                    customerCount--;
                    return;
                }
            }
        }
    }
    printf("Room not booked or does not exist.\n");
}

int main() {
    int choice;
    initializeRooms();

    do {
        printf("\nHotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book Room\n");
        printf("3. Display Customers\n");
        printf("4. Check-Out\n");
        printf("5. Exit\n");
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
                displayCustomers();
                break;
            case 4:
                checkOut();
                break;
            case 5:
                printf("Exiting the system...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}