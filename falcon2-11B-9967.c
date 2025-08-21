//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store hotel information
typedef struct {
    char name[50];
    char address[100];
    int capacity;
} Hotel;

// Structure to store customer information
typedef struct {
    char name[50];
    char roomNo[10];
    char arrivalDate[10];
    char departureDate[10];
    int totalPrice;
} Customer;

// Function to allocate memory for hotel structure
Hotel* allocateHotel() {
    Hotel* newHotel = (Hotel*) malloc(sizeof(Hotel));
    if (newHotel == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newHotel->name, "C Hotel");
    strcpy(newHotel->address, "123 Main St.");
    newHotel->capacity = 100;
    return newHotel;
}

// Function to allocate memory for customer structure
Customer* allocateCustomer() {
    Customer* newCustomer = (Customer*) malloc(sizeof(Customer));
    if (newCustomer == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newCustomer->name, "John Doe");
    strcpy(newCustomer->roomNo, "101");
    strcpy(newCustomer->arrivalDate, "2022-01-01");
    strcpy(newCustomer->departureDate, "2022-01-10");
    newCustomer->totalPrice = 500;
    return newCustomer;
}

// Function to print hotel information
void printHotel(Hotel* hotel) {
    printf("Hotel Name: %s\n", hotel->name);
    printf("Address: %s\n", hotel->address);
    printf("Capacity: %d\n", hotel->capacity);
}

// Function to print customer information
void printCustomer(Customer* customer) {
    printf("Name: %s\n", customer->name);
    printf("Room No: %s\n", customer->roomNo);
    printf("Arrival Date: %s\n", customer->arrivalDate);
    printf("Departure Date: %s\n", customer->departureDate);
    printf("Total Price: $%.2f\n", customer->totalPrice);
}

// Function to calculate total price for a customer
float calculateTotalPrice(Customer* customer) {
    int days = 0;
    if (strcmp(customer->arrivalDate, "")!= 0) {
        days = strtol(customer->arrivalDate, NULL, 10) - strtol(customer->departureDate, NULL, 10);
    }
    return (days * 50.00) + 500.00;
}

// Function to book a customer
void bookCustomer(Customer* customer, Hotel* hotel) {
    printf("Booking successful!\n");
    printf("Room No: %s\n", customer->roomNo);
    printf("Arrival Date: %s\n", customer->arrivalDate);
    printf("Departure Date: %s\n", customer->departureDate);
    printf("Total Price: $%.2f\n", calculateTotalPrice(customer));
}

// Function to display menu
void displayMenu() {
    printf("1. View hotel information\n");
    printf("2. Book a customer\n");
    printf("3. Calculate total price for a customer\n");
    printf("4. Quit\n");
}

// Main function
int main() {
    Hotel* hotel = allocateHotel();
    Customer* customer = allocateCustomer();
    while (1) {
        displayMenu();
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Hotel Name: %s\n", hotel->name);
                printf("Address: %s\n", hotel->address);
                printf("Capacity: %d\n", hotel->capacity);
                break;
            case 2:
                printf("Enter customer name: ");
                scanf("%s", customer->name);
                printf("Enter customer room number: ");
                scanf("%s", customer->roomNo);
                printf("Enter customer arrival date (YYYY-MM-DD): ");
                scanf("%s", customer->arrivalDate);
                printf("Enter customer departure date (YYYY-MM-DD): ");
                scanf("%s", customer->departureDate);
                printf("Enter customer total price: ");
                scanf("%f", &customer->totalPrice);
                bookCustomer(customer, hotel);
                break;
            case 3:
                printf("Enter customer name: ");
                scanf("%s", customer->name);
                printf("Enter customer arrival date (YYYY-MM-DD): ");
                scanf("%s", customer->arrivalDate);
                printf("Enter customer departure date (YYYY-MM-DD): ");
                scanf("%s", customer->departureDate);
                printf("Total price: $%.2f\n", calculateTotalPrice(customer));
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
                break;
        }
    }
    return 0;
}