//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    int roomNumber;
    char customerName[50];
    int nights;
    double pricePerNight;
    int isAvailable; // 1 for available, 0 for not
} Room;

typedef struct {
    char name[50];
    char address[100];
    char phone[15];
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int roomCount = 0;
int customerCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 100; // Starting room numbers from 100
        rooms[i].isAvailable = 1; // All rooms are available initially
        rooms[i].pricePerNight = 100.0; // Assuming a flat rate for simplicity
    }
    roomCount = MAX_ROOMS;
}

void addCustomer(char *name, char *address, char *phone) {
    if (customerCount < MAX_CUSTOMERS) {
        strcpy(customers[customerCount].name, name);
        strcpy(customers[customerCount].address, address);
        strcpy(customers[customerCount].phone, phone);
        customerCount++;
    } else {
        printf("Customer limit reached. Unable to add more customers.\n");
    }
}

void bookRoom() {
    int roomNumber, nights;
    char customerName[50];
    
    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    printf("Enter customer name: ");
    scanf(" %[^\n]", customerName);
    printf("Enter number of nights: ");
    scanf("%d", &nights);
    
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNumber && rooms[i].isAvailable) {
            rooms[i].isAvailable = 0;
            strcpy(rooms[i].customerName, customerName);
            rooms[i].nights = nights;
            printf("Room %d booked for %s for %d nights.\n", roomNumber, customerName, nights);
            return;
        }
    }
    printf("Room %d is either not available or does not exist.\n", roomNumber);
}

void checkoutRoom() {
    int roomNumber;
    printf("Enter room number to checkout: ");
    scanf("%d", &roomNumber);
    
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNumber && !rooms[i].isAvailable) {
            double totalPrice = rooms[i].pricePerNight * rooms[i].nights;
            printf("Total amount due for Room %d: $%.2f\n", roomNumber, totalPrice);
            rooms[i].isAvailable = 1; // Mark the room as available
            printf("Checked out from Room %d.\n", roomNumber);
            return;
        }
    }
    printf("Room %d is either not booked or does not exist.\n", roomNumber);
}

void displayRooms() {
    printf("Room Number | Availability | Price per Night\n");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < roomCount; i++) {
        printf("%d\t\t%s\t\t$%.2f\n", rooms[i].roomNumber,
               rooms[i].isAvailable ? "Available" : "Not Available",
               rooms[i].pricePerNight);
    }
}

void displayCustomers() {
    printf("Customers List:\n");
    printf("------------------------------------\n");
    for (int i = 0; i < customerCount; i++) {
        printf("Name: %s, Address: %s, Phone: %s\n", 
                customers[i].name,customers[i].address, customers[i].phone);
    }
}

int main() {
    int choice;
    
    initializeRooms();
    
    do {
        printf("\nHotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Checkout Room\n");
        printf("4. Add Customer\n");
        printf("5. Display Customers\n");
        printf("6. Exit\n");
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
                checkoutRoom();
                break;
            case 4:
                {
                    char name[50], address[100], phone[15];
                    printf("Enter name: ");
                    scanf(" %[^\n]", name);
                    printf("Enter address: ");
                    scanf(" %[^\n]", address);
                    printf("Enter phone: ");
                    scanf(" %[^\n]", phone);
                    addCustomer(name, address, phone);
                }
                break;
            case 5:
                displayCustomers();
                break;
            case 6:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}