//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_ADDRESS_LENGTH 100
#define MAX_CUSTOMERS 100

// Define the customer struct
struct customer {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
};

// Define the hotel struct
struct hotel {
    int num_rooms;
    struct customer customers[MAX_CUSTOMERS];
};

// Function to add a customer to the hotel
void add_customer(struct hotel *hotel, struct customer customer) {
    if (hotel->num_rooms > 0) {
        hotel->customers[hotel->num_rooms - 1] = customer;
        hotel->num_rooms--;
    } else {
        printf("Hotel is full.\n");
    }
}

// Function to remove a customer from the hotel
void remove_customer(struct hotel *hotel, int index) {
    if (index >= 0 && index < hotel->num_rooms) {
        hotel->customers[index] = hotel->customers[hotel->num_rooms - 1];
        hotel->num_rooms--;
    } else {
        printf("Invalid index.\n");
    }
}

// Function to print the customer list
void print_customer_list(struct hotel *hotel) {
    for (int i = 0; i < hotel->num_rooms; i++) {
        printf("%s, %s\n", hotel->customers[i].name, hotel->customers[i].address);
    }
}

int main() {
    // Create a hotel with 100 rooms
    struct hotel hotel = {100, {0}};

    // Add 5 customers to the hotel
    struct customer customers[5] = {
        {"John Doe", "123 Main St"},
        {"Jane Doe", "456 Oak St"},
        {"Bob Smith", "789 Maple Ave"},
        {"Alice Johnson", "910 Elm St"},
        {"Mark Lee", "567 Oak St"}
    };
    for (int i = 0; i < 5; i++) {
        add_customer(&hotel, customers[i]);
    }

    // Remove the first customer from the hotel
    remove_customer(&hotel, 0);

    // Print the customer list
    print_customer_list(&hotel);

    return 0;
}