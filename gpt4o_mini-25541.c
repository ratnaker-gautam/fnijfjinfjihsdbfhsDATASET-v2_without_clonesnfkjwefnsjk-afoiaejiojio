//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    int room_number;
    char customer_name[50];
    int is_occupied;
} Room;

typedef struct {
    char name[50];
    int age;
    char address[100];
    char phone[15];
} Customer;

Room rooms[MAX_ROOMS];
Customer customers[MAX_CUSTOMERS];
int room_count = 0;
int customer_count = 0;

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_occupied = 0;
        strcpy(rooms[i].customer_name, ""); // empty string
    }
}

void add_customer() {
    if (customer_count >= MAX_CUSTOMERS) {
        printf("Cannot add more customers. Limit reached.\n");
        return;
    }

    Customer new_customer;
    printf("Enter name: ");
    scanf("%s", new_customer.name);
    printf("Enter age: ");
    scanf("%d", &new_customer.age);
    printf("Enter address: ");
    scanf("%s", new_customer.address);
    printf("Enter phone: ");
    scanf("%s", new_customer.phone);

    customers[customer_count++] = new_customer;
    printf("Customer added successfully!\n");
}

void allocate_room() {
    int room_number;
    char customer_name[50];

    printf("Enter room number (1 - %d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (rooms[room_number - 1].is_occupied) {
        printf("Room %d is already occupied.\n", room_number);
        return;
    }

    printf("Enter customer name: ");
    scanf("%s", customer_name);

    for (int i = 0; i < customer_count; i++) {
        if (strcmp(customers[i].name, customer_name) == 0) {
            rooms[room_number - 1].is_occupied = 1;
            strcpy(rooms[room_number - 1].customer_name, customer_name);
            printf("Room %d allocated to %s.\n", room_number, customer_name);
            return;
        }
    }

    printf("Customer not found. Please add the customer first.\n");
}

void deallocate_room() {
    int room_number;

    printf("Enter room number to deallocate: ");
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (!rooms[room_number - 1].is_occupied) {
        printf("Room %d is not occupied.\n", room_number);
        return;
    }

    rooms[room_number - 1].is_occupied = 0;
    strcpy(rooms[room_number - 1].customer_name, "");
    printf("Room %d has been deallocated.\n", room_number);
}

void view_rooms() {
    printf("Room Number\tCustomer Name\tStatus\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", 
               rooms[i].room_number, 
               rooms[i].is_occupied ? rooms[i].customer_name : "Available", 
               rooms[i].is_occupied ? "Occupied" : "Available");
    }
}

void menu() {
    int choice;

    do {
        printf("\nHotel Management System\n");
        printf("1. Add Customer\n");
        printf("2. Allocate Room\n");
        printf("3. Deallocate Room\n");
        printf("4. View Rooms\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_customer();
                break;
            case 2:
                allocate_room();
                break;
            case 3:
                deallocate_room();
                break;
            case 4:
                view_rooms();
                break;
            case 5:
                printf("Exiting the system.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);
}

int main() {
    initialize_rooms();
    menu();
    return 0;
}