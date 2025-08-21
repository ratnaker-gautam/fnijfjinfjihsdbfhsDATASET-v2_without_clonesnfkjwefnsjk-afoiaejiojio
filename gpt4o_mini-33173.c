//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    int roomNumber;
    char roomType[20];
    int isOccupied;
} Room;

typedef struct {
    char name[50];
    int age;
    char phone[15];
    int roomNumber;
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int roomCount = 0, customerCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        sprintf(rooms[i].roomType, "Type %d", (i % 3) + 1); // Room types 1, 2, 3 cyclically
        rooms[i].isOccupied = 0; // Initialize as not occupied
    }
    roomCount = MAX_ROOMS;
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < roomCount; i++) {
        if (!rooms[i].isOccupied) {
            printf("Room Number: %d, Room Type: %s\n", rooms[i].roomNumber, rooms[i].roomType);
        }
    }
}

void checkIn() {
    if (customerCount >= MAX_CUSTOMERS) {
        printf("\nSorry, no more customers can be checked in!\n");
        return;
    }
    int roomNumber;
    printf("\nEnter Room Number for Check-in: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > roomCount || rooms[roomNumber - 1].isOccupied) {
        printf("Invalid Room Number or Room is already occupied!\n");
        return;
    }

    Customer newCustomer;
    printf("Enter Customer Name: ");
    scanf("%s", newCustomer.name);
    printf("Enter Customer Age: ");
    scanf("%d", &newCustomer.age);
    printf("Enter Customer Phone: ");
    scanf("%s", newCustomer.phone);
    newCustomer.roomNumber = roomNumber;
    customers[customerCount++] = newCustomer;

    rooms[roomNumber - 1].isOccupied = 1; // Mark the room as occupied
    printf("Checked in %s to Room %d successfully!\n", newCustomer.name, roomNumber);
}

void checkOut() {
    int roomNumber;
    printf("\nEnter Room Number for Check-out: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > roomCount || !rooms[roomNumber - 1].isOccupied) {
        printf("Invalid Room Number or Room is not occupied!\n");
        return;
    }

    rooms[roomNumber - 1].isOccupied = 0; // Mark the room as not occupied

    // Find and remove customer
    for (int i = 0; i < customerCount; i++) {
        if (customers[i].roomNumber == roomNumber) {
            printf("Checked out %s from Room %d successfully!\n", customers[i].name, roomNumber);
            // Shift customers
            for (int j = i; j < customerCount - 1; j++) {
                customers[j] = customers[j + 1];
            }
            customerCount--;
            break;
        }
    }
}

void viewCustomers() {
    printf("\nCurrently Checked-in Customers:\n");
    for (int i = 0; i < customerCount; i++) {
        printf("Name: %s, Age: %d, Phone: %s, Room Number: %d\n", 
               customers[i].name, customers[i].age, customers[i].phone, customers[i].roomNumber);
    }
}

void menu() {
    int choice;

    while (1) {
        printf("\nHotel Management System Menu:\n");
        printf("1. Display Available Rooms\n");
        printf("2. Check-in\n");
        printf("3. Check-out\n");
        printf("4. View Customers\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                viewCustomers();
                break;
            case 5:
                printf("Thank you for using the Hotel Management System!\n");
                exit(0);
            default:
                printf("Invalid option, try again!\n");
        }
    }
}

int main() {
    initializeRooms();
    menu();
    return 0;
}