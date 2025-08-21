//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    int roomNumber;
    char type[20];
    float price;
    int available;
} Room;

typedef struct {
    int customerID;
    char name[50];
    int age;
    char phoneNumber[15];
    int roomNumber;
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int roomCount = 0, customerCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        if (i < 50) {
            strcpy(rooms[i].type, "Single");
            rooms[i].price = 100.0;
        } else {
            strcpy(rooms[i].type, "Double");
            rooms[i].price = 150.0;
        }
        rooms[i].available = 1; // Room is available
    }
    roomCount = MAX_ROOMS;
}

void displayRooms() {
    printf("\nRoom Number\tType\tPrice\tAvailable\n");
    printf("----------------------------------------------\n");
    for (int i = 0; i < roomCount; i++) {
        printf("%d\t\t%s\t%.2f\t%s\n", rooms[i].roomNumber, rooms[i].type, rooms[i].price,
               rooms[i].available ? "Yes" : "No");
    }
}

void registerCustomer() {
    if (customerCount >= MAX_CUSTOMERS) {
        printf("Customer limit reached. Cannot register more customers.\n");
        return;
    }

    Customer newCustomer;
    printf("Enter customer ID: ");
    scanf("%d", &newCustomer.customerID);
    printf("Enter customer name: ");
    scanf(" %[^\n]", newCustomer.name);
    printf("Enter customer age: ");
    scanf("%d", &newCustomer.age);
    printf("Enter phone number: ");
    scanf("%s", newCustomer.phoneNumber);

    printf("Select room number (1 to %d): ", roomCount);
    int roomSelection;
    scanf("%d", &roomSelection);
    
    if (roomSelection < 1 || roomSelection > roomCount || rooms[roomSelection - 1].available == 0) {
        printf("Invalid room selection or room not available.\n");
        return;
    }

    newCustomer.roomNumber = roomSelection;
    customers[customerCount] = newCustomer;
    customers[customerCount].roomNumber = roomSelection;
    rooms[roomSelection - 1].available = 0; // Mark room as unavailable
    customerCount++;

    printf("Customer registered successfully!\n");
}

void displayCustomers() {
    printf("\nID\tName\t\tAge\tRoom Number\n");
    printf("------------------------------------------\n");
    for (int i = 0; i < customerCount; i++) {
        printf("%d\t%s\t%d\t%d\n", customers[i].customerID, customers[i].name,
               customers[i].age, customers[i].roomNumber);
    }
}

void checkOutCustomer() {
    int roomNum;
    printf("Enter room number to check out: ");
    scanf("%d", &roomNum);
    
    if (roomNum < 1 || roomNum > roomCount || rooms[roomNum - 1].available == 1) {
        printf("Invalid room number or room is not occupied.\n");
        return;
    }

    for (int i = 0; i < customerCount; i++) {
        if (customers[i].roomNumber == roomNum) {
            rooms[roomNum - 1].available = 1; // Mark room as available
            printf("Customer %s checked out successfully.\n", customers[i].name);
            for (int j = i; j < customerCount - 1; j++) {
                customers[j] = customers[j + 1]; // Shift customers
            }
            customerCount--;
            return;
        }
    }
    printf("No customer found for room number %d.\n", roomNum);
}

int main() {
    initializeRooms();
    int choice;

    do {
        printf("\nHotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Register Customer\n");
        printf("3. Display Customers\n");
        printf("4. Check Out Customer\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                registerCustomer();
                break;
            case 3:
                displayCustomers();
                break;
            case 4:
                checkOutCustomer();
                break;
            case 0:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}