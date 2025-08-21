//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_NAME_LENGTH 50
#define MAX_ROOM_TYPES 5
#define MAX_ROOMS 10

typedef struct {
    int roomNumber;
    char type[MAX_NAME_LENGTH];
    int availability; // 1 for available, 0 for not available
    float price;
} Room;

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char gender;
    int roomNumber;
    int isCheckedIn; // 1 for checked in, 0 for not checked in
} Customer;

Room rooms[MAX_ROOM_TYPES][MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int customerCount = 0;

void initializeRooms() {
    strcpy(rooms[0][0].type, "Single");
    rooms[0][0].roomNumber = 101;
    rooms[0][0].availability = 1;
    rooms[0][0].price = 50.0;

    strcpy(rooms[0][1].type, "Double");
    rooms[0][1].roomNumber = 102;
    rooms[0][1].availability = 1;
    rooms[0][1].price = 75.0;

    // Initialize more rooms if needed
    for (int i = 2; i < MAX_ROOMS; i++) {
        rooms[0][i].availability = 1;
        rooms[0][i].price = 0; // Set appropriate pricing and room types
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room Number\tType\tPrice\n");
    for (int i = 0; i < MAX_ROOM_TYPES; i++) {
        for (int j = 0; j < MAX_ROOMS; j++) {
            if (rooms[i][j].availability) {
                printf("%d\t\t%s\t%.2f\n", rooms[i][j].roomNumber, rooms[i][j].type, rooms[i][j].price);
            }
        }
    }
}

void checkInCustomer() {
    if (customerCount >= MAX_CUSTOMERS) {
        printf("Customer limit reached.\n");
        return;
    }

    Customer newCustomer;
    printf("Enter Customer ID: ");
    scanf("%d", &newCustomer.id);
    printf("Enter Customer Name: ");
    scanf(" %[^\n]%*c", newCustomer.name); // Read string with spaces
    printf("Enter Customer Age: ");
    scanf("%d", &newCustomer.age);
    printf("Enter Customer Gender (M/F): ");
    scanf(" %c", &newCustomer.gender);
    printf("Select Room Number to Check In: ");
    scanf("%d", &newCustomer.roomNumber);
    
    // Search for room:
    for (int i = 0; i < MAX_ROOM_TYPES; i++) {
        for (int j = 0; j < MAX_ROOMS; j++) {
            if (rooms[i][j].roomNumber == newCustomer.roomNumber && rooms[i][j].availability) {
                rooms[i][j].availability = 0; // Mark room as booked
                newCustomer.isCheckedIn = 1;
                customers[customerCount++] = newCustomer;
                printf("Customer %s checked in to room %d.\n", newCustomer.name, newCustomer.roomNumber);
                return;
            }
        }
    }
    
    printf("Room not available or does not exist.\n");
}

void checkOutCustomer() {
    int roomNumber;
    printf("Enter Room Number to Check Out: ");
    scanf("%d", &roomNumber);

    for (int i = 0; i < customerCount; i++) {
        if (customers[i].roomNumber == roomNumber && customers[i].isCheckedIn) {
            customers[i].isCheckedIn = 0; // Mark customer as checked-out
            
            // Free the room
            for (int j = 0; j < MAX_ROOM_TYPES; j++) {
                for (int k = 0; k < MAX_ROOMS; k++) {
                    if (rooms[j][k].roomNumber == roomNumber) {
                        rooms[j][k].availability = 1; // Mark room as available
                        printf("Customer %s checked out from room %d.\n", customers[i].name, roomNumber);
                        return;
                    }
                }
            }
        }
    }
    printf("No record of checked in customer found for room %d.\n", roomNumber);
}

void displayAllCustomers() {
    printf("\nCurrently Checked In Customers:\n");
    printf("ID\tName\t\tAge\tGender\tRoom Number\n");
    for (int i = 0; i < customerCount; i++) {
        if (customers[i].isCheckedIn) {
            printf("%d\t%s\t\t%d\t%c\t%d\n", customers[i].id, customers[i].name, customers[i].age, customers[i].gender, customers[i].roomNumber);
        }
    }
}

int main() {
    int choice;
    
    initializeRooms();
    
    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Check In Customer\n");
        printf("3. Check Out Customer\n");
        printf("4. Display All Customers\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                checkInCustomer();
                break;
            case 3:
                checkOutCustomer();
                break;
            case 4:
                displayAllCustomers();
                break;
            case 5:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}