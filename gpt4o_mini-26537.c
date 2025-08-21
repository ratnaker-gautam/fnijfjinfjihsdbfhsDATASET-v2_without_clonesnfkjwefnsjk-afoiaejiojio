//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_ROOMS 50

typedef struct {
    int room_number;
    int is_occupied;
    float price_per_night;
} Room;

typedef struct {
    int id;
    char name[50];
    int age;
    char address[100];
    int room_number;
    int number_of_nights;
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int customer_count = 0;

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_occupied = 0; // available
        rooms[i].price_per_night = (i + 1) * 50; // Price per night based on room number
    }
}

void display_rooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_occupied) {
            printf("Room Number: %d | Price per Night: $%.2f\n", rooms[i].room_number, rooms[i].price_per_night);
        }
    }
}

int allocate_room(int customer_id) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_occupied) {
            rooms[i].is_occupied = 1;
            return rooms[i].room_number;
        }
    }
    return -1; // No rooms available
}

void register_customer() {
    if (customer_count >= MAX_CUSTOMERS) {
        printf("Customer limit reached!\n");
        return;
    }
    Customer new_customer;
    new_customer.id = customer_count + 1;
    printf("Enter your Name: ");
    scanf(" %[^\n]s", new_customer.name);
    printf("Enter your Age: ");
    scanf("%d", &new_customer.age);
    printf("Enter your Address: ");
    scanf(" %[^\n]s", new_customer.address);
    
    new_customer.room_number = allocate_room(new_customer.id);
    if (new_customer.room_number == -1) {
        printf("No rooms available!\n");
        return;
    }
    
    printf("Enter Number of Nights: ");
    scanf("%d", &new_customer.number_of_nights);
    
    customers[customer_count++] = new_customer;
    
    printf("Registration successful! Room Number: %d\n", new_customer.room_number);
}

void display_customers() {
    printf("\nRegistered Customers:\n");
    for (int i = 0; i < customer_count; i++) {
        printf("ID: %d | Name: %s | Age: %d | Address: %s | Room Number: %d | Nights: %d\n",
               customers[i].id, customers[i].name, customers[i].age,
               customers[i].address, customers[i].room_number, 
               customers[i].number_of_nights);
    }
}

void checkout_customer(int customer_id) {
    for (int i = 0; i < customer_count; i++) {
        if (customers[i].id == customer_id) {
            int room_number = customers[i].room_number;
            rooms[room_number - 1].is_occupied = 0; // Mark room as available
            float total_bill = rooms[room_number - 1].price_per_night * customers[i].number_of_nights;
            printf("Checkout successful! Total Bill: $%.2f\n", total_bill);
            
            // Shift customers array
            for (int j = i; j < customer_count - 1; j++) {
                customers[j] = customers[j + 1];
            }
            customer_count--;
            return;
        }
    }
    printf("Customer ID not found!\n");
}

void menu() {
    printf("Welcome to the Hotel Management System\n");
    printf("1. Register Customer\n");
    printf("2. Display Customers\n");
    printf("3. Checkout Customer\n");
    printf("4. Display Available Rooms\n");
    printf("5. Exit\n");
}

int main() {
    initialize_rooms();
    int choice;
    
    while (1) {
        menu();
        printf("Select an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                register_customer();
                break;
            case 2:
                display_customers();
                break;
            case 3: {
                int customer_id;
                printf("Enter Your Customer ID to Checkout: ");
                scanf("%d", &customer_id);
                checkout_customer(customer_id);
                break;
            }
            case 4:
                display_rooms();
                break;
            case 5:
                printf("Exiting the system. Thank you!\n");
                exit(0); // Exit from the program
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}