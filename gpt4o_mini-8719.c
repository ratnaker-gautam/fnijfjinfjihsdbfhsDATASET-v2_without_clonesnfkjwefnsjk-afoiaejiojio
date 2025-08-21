//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    int roomNumber;
    int isAvailable;
    float price;
} Room;

typedef struct {
    int customerId;
    char name[50];
    int roomNumber;
    int stayDuration; // in days
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int totalRooms = 0;
int totalCustomers = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isAvailable = 1; // All rooms available initially
        rooms[i].price = (float)(rand() % 100 + 50); // Random price between 50 and 150
    }
    totalRooms = MAX_ROOMS;
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < totalRooms; i++) {
        if (rooms[i].isAvailable) {
            printf("Room %d - Price: $%.2f\n", rooms[i].roomNumber, rooms[i].price);
        }
    }
}

void bookRoom() {
    if (totalCustomers >= MAX_CUSTOMERS) {
        printf("Cannot add more customers, maximum limit reached!\n");
        return;
    }

    int roomNumber;
    printf("Enter Room Number to book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > totalRooms || !rooms[roomNumber - 1].isAvailable) {
        printf("Room is not available!\n");
        return;
    }

    customers[totalCustomers].customerId = totalCustomers + 1;
    printf("Enter Customer Name: ");
    scanf("%s", customers[totalCustomers].name);
    customers[totalCustomers].roomNumber = roomNumber;

    printf("Enter Stay Duration (in days): ");
    scanf("%d", &customers[totalCustomers].stayDuration);

    rooms[roomNumber - 1].isAvailable = 0; // Mark room as not available
    totalCustomers++;
    printf("Room %d booked for customer %s for %d days.\n", roomNumber, customers[totalCustomers - 1].name, customers[totalCustomers - 1].stayDuration);
}

void checkoutRoom() {
    int customerId;
    printf("Enter Customer ID to checkout: ");
    scanf("%d", &customerId);

    int found = 0;
    for (int i = 0; i < totalCustomers; i++) {
        if (customers[i].customerId == customerId && customers[i].roomNumber > 0) {
            found = 1;
            printf("Customer %s checked out from Room %d\n", customers[i].name, customers[i].roomNumber);
            rooms[customers[i].roomNumber - 1].isAvailable = 1; // Mark room as available
            customers[i].roomNumber = -1; // Invalidate room number
            break;
        }
    }

    if (!found) {
        printf("Customer ID not found!\n");
    }
}

void displayAllCustomerRecords() {
    if (totalCustomers == 0) {
        printf("No customer records found!\n");
        return;
    }

    printf("\nCustomer Records:\n");
    for (int i = 0; i < totalCustomers; i++) {
        if (customers[i].roomNumber > 0) {
            printf("ID: %d, Name: %s, Room Number: %d, Stay Duration: %d days\n",
                   customers[i].customerId, customers[i].name,
                   customers[i].roomNumber, customers[i].stayDuration);
        }
    }
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book Room\n");
    printf("3. Checkout Room\n");
    printf("4. Display All Customer Records\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    int choice;
    initializeRooms();

    do {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkoutRoom();
                break;
            case 4:
                displayAllCustomerRecords();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}