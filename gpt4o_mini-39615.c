//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_ROOMS 50

typedef struct {
    int roomNumber;
    char type[20]; // Single, Double, Suite
    float price;
    int isAvailable;
} Room;

typedef struct {
    int customerId;
    char name[50];
    char phone[15];
    int roomNumber;
    int stayDuration; // in days
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int roomCount = 0;
int customerCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        if (i % 3 == 0)
            strcpy(rooms[i].type, "Suite");
        else if (i % 3 == 1)
            strcpy(rooms[i].type, "Double");
        else
            strcpy(rooms[i].type, "Single");
            
        rooms[i].price = (i % 3 == 0) ? 150.0 : ((i % 3 == 1) ? 100.0 : 70.0);
        rooms[i].isAvailable = 1;
        roomCount++;
    }
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room No\tType\tPrice\tAvailability\n");
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].isAvailable) {
            printf("%d\t%s\t%.2f\t%s\n", rooms[i].roomNumber, rooms[i].type, rooms[i].price, "Available");
        }
    }
}

void checkIn() {
    if (customerCount >= MAX_CUSTOMERS) {
        printf("No more customers can be checked in at this time.\n");
        return;
    }
    
    int roomNumber;
    printf("Enter Room Number for Check-In: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].isAvailable) {
        printf("Invalid room selection or room is not available.\n");
        return;
    }
    
    customers[customerCount].customerId = customerCount + 1;
    printf("Enter Customer Name: ");
    getchar(); // to consume the newline character
    fgets(customers[customerCount].name, 50, stdin);
    customers[customerCount].name[strcspn(customers[customerCount].name, "\n")] = 0; // remove newline
    printf("Enter Phone Number: ");
    fgets(customers[customerCount].phone, 15, stdin);
    customers[customerCount].phone[strcspn(customers[customerCount].phone, "\n")] = 0; // remove newline
    printf("Enter Stay Duration (in days): ");
    scanf("%d", &customers[customerCount].stayDuration);
    
    customers[customerCount].roomNumber = roomNumber;
    rooms[roomNumber - 1].isAvailable = 0; // Room is now occupied
    customerCount++;
    
    printf("Check-In successful! Customer ID: %d\n", customers[customerCount - 1].customerId);
}

void checkOut() {
    int customerId;
    printf("Enter Customer ID for Check-Out: ");
    scanf("%d", &customerId);

    if (customerId < 1 || customerId > customerCount) {
        printf("Invalid Customer ID.\n");
        return;
    }
    
    int roomNumber = customers[customerId - 1].roomNumber;
    rooms[roomNumber - 1].isAvailable = 1; // Room is now available
    printf("Check-Out successful for Customer ID: %d. Room %d is now available.\n", customerId, roomNumber);
}

void displayCustomers() {
    printf("\nCurrent Customers:\n");
    printf("ID\tName\t\tPhone\t\tRoom No.\tStay Duration\n");
    for (int i = 0; i < customerCount; i++) {
        printf("%d\t%s\t%s\t%d\t\t%d\n", customers[i].customerId, customers[i].name, customers[i].phone, customers[i].roomNumber, customers[i].stayDuration);
    }
}

void menu() {
    int choice;
    while (1) {
        printf("\n==== Hotel Management System ====\n");
        printf("1. View Rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. View Current Customers\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: displayRooms(); break;
            case 2: checkIn(); break;
            case 3: checkOut(); break;
            case 4: displayCustomers(); break;
            case 5: exit(0);
            default: printf("Invalid Option! Please try again.\n");
        }
    }
}

int main() {
    initializeRooms();
    menu();
    return 0;
}