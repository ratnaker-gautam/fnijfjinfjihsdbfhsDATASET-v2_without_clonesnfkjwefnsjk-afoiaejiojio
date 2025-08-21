//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define the inventory structure
typedef struct InventoryItem {
    char name[20];
    int quantity;
    double price;
} InventoryItem;

// Define the customer structure
typedef struct Customer {
    char name[20];
    char address[50];
    int phoneNum;
    double totalSpent;
} Customer;

// Define the staff structure
typedef struct Staff {
    char name[20];
    int employeeID;
    double salary;
} Staff;

// Create a list of inventory items
InventoryItem inventory[] = {
    {"Acetaminophen", 100, 5.0},
    {"Ibuprofen", 50, 6.0},
    {"Tylenol", 25, 4.0},
    {"Aspirin", 75, 3.0}
};

// Create a list of customers
Customer customers[] = {
    {"John Doe", "123 Main St.", 12345, 200.0},
    {"Jane Doe", "456 Oak Ave.", 54321, 150.0},
    {"Bill Smith", "789 Oak St.", 65412, 250.0}
};

// Create a list of staff
Staff staff[] = {
    {"Mary Jones", 1, 2000.0},
    {"John Smith", 2, 2500.0},
    {"Jane Doe", 3, 3000.0}
};

// Main function
int main() {
    // Print the inventory
    printf("Inventory:\n");
    for (int i = 0; i < 4; i++) {
        printf("%s - %d - %.2lf\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }

    // Print the customers
    printf("\nCustomers:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s - %s - %d - %.2lf\n", customers[i].name, customers[i].address, customers[i].phoneNum, customers[i].totalSpent);
    }

    // Print the staff
    printf("\nStaff:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s - %d - %.2lf\n", staff[i].name, staff[i].employeeID, staff[i].salary);
    }

    return 0;
}