//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold room details
typedef struct {
    int room_number;
    char type[20];
    float price;
    int is_booked; // 0 for available, 1 for booked
} Room;

// Structure to hold customer details
typedef struct {
    char name[50];
    char contact[15];
    int room_number;
} Customer;

// Function prototypes
void initialize_rooms(Room rooms[], int size);
void display_available_rooms(Room rooms[], int size);
void book_room(Room rooms[], Customer customers[], int size);
void check_out_room(Room rooms[], Customer customers[], int size);
void list_customers(Customer customers[], int count);

int main() {
    const int room_count = 5;
    Room rooms[room_count];
    Customer customers[room_count];
    int customer_count = 0;
    int choice;

    initialize_rooms(rooms, room_count);

    do {
        printf("\nWelcome to Imaginarium Hotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Check Out a Room\n");
        printf("4. List Customers\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_available_rooms(rooms, room_count);
                break;
            case 2:
                book_room(rooms, customers, room_count);
                customer_count++;
                break;
            case 3:
                check_out_room(rooms, customers, customer_count);
                break;
            case 4:
                list_customers(customers, customer_count);
                break;
            case 5:
                printf("Thank you for using Imaginarium Hotel Management System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Initialize rooms with some data
void initialize_rooms(Room rooms[], int size) {
    for (int i = 0; i < size; i++) {
        rooms[i].room_number = i + 101; // Room numbers start from 101
        sprintf(rooms[i].type, "Standard %d", (i + 1)); // Type of rooms
        rooms[i].price = 100.0 + (20.0 * i); // Incremental room prices
        rooms[i].is_booked = 0; // All rooms are initially available
    }
}

// Display available rooms
void display_available_rooms(Room rooms[], int size) {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < size; i++) {
        if (rooms[i].is_booked == 0) {
            printf("Room Number: %d | Type: %s | Price: $%.2f\n", 
                   rooms[i].room_number, rooms[i].type, rooms[i].price);
        }
    }
}

// Book a room for a customer
void book_room(Room rooms[], Customer customers[], int size) {
    int room_number;

    printf("Enter the room number you want to book: ");
    scanf("%d", &room_number);

    for (int i = 0; i < size; i++) {
        if (rooms[i].room_number == room_number) {
            if (rooms[i].is_booked == 0) {
                rooms[i].is_booked = 1;

                printf("Enter customer name: ");
                scanf("%s", customers[size].name);
                
                printf("Enter customer contact: ");
                scanf("%s", customers[size].contact);

                customers[size].room_number = room_number;
                printf("Room %d booked successfully for %s.\n", room_number, customers[size].name);
                return;
            } else {
                printf("Sorry, room %d is already booked.\n", room_number);
                return;
            }
        }
    }
    printf("Room number %d does not exist!\n", room_number);
}

// Check out a customer
void check_out_room(Room rooms[], Customer customers[], int size) {
    int room_number;

    printf("Enter the room number to check out: ");
    scanf("%d", &room_number);

    for (int i = 0; i < size; i++) {
        if (customers[i].room_number == room_number) {
            for (int j = 0; j < size; j++) {
                if (rooms[j].room_number == room_number) {
                    rooms[j].is_booked = 0; // Mark room as available
                    printf("Room %d checked out successfully for %s.\n", room_number, customers[i].name);
                    return;
                }
            }
        }
    }
    printf("No customer found in room number %d!\n", room_number);
}

// List all customers
void list_customers(Customer customers[], int count) {
    printf("\nList of Customers:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s | Contact: %s | Room Number: %d\n", 
               customers[i].name, customers[i].contact, customers[i].room_number);
    }
}