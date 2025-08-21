//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_CUSTOMERS 100

struct Room {
    int room_number;
    int room_type;  // 1 for single, 2 for double, 3 for suite
    int room_price;
    int room_status;  // 0 for available, 1 for occupied
};

struct Customer {
    int customer_id;
    char customer_name[50];
    char customer_address[100];
    char customer_phone[20];
    char customer_email[50];
};

struct Booking {
    int booking_id;
    int room_number;
    int customer_id;
    int check_in_date;
    int check_out_date;
};

// Function to initialize the hotel rooms
void initialize_rooms(struct Room *rooms) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].room_type = rand() % 3 + 1;
        rooms[i].room_price = rand() % 1000 + 100;
        rooms[i].room_status = 0;
    }
}

// Function to initialize the hotel customers
void initialize_customers(struct Customer *customers) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].customer_id = i + 1;
        sprintf(customers[i].customer_name, "Customer %d", i + 1);
        sprintf(customers[i].customer_address, "Address %d", i + 1);
        sprintf(customers[i].customer_phone, "Phone %d", i + 1);
        sprintf(customers[i].customer_email, "Email %d", i + 1);
    }
}

// Function to book a room
int book_room(struct Room *rooms, int room_number, int customer_id, int check_in_date, int check_out_date) {
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return -1;
    }

    if (customer_id < 1 || customer_id > MAX_CUSTOMERS) {
        printf("Invalid customer ID.\n");
        return -1;
    }

    if (check_in_date < 1 || check_out_date < 1) {
        printf("Invalid check-in or check-out date.\n");
        return -1;
    }

    if (rooms[room_number - 1].room_status == 1) {
        printf("Room is already occupied.\n");
        return -1;
    }

    rooms[room_number - 1].room_status = 1;

    // Create a new booking
    struct Booking booking;
    booking.booking_id = rand() % 10000 + 1;
    booking.room_number = room_number;
    booking.customer_id = customer_id;
    booking.check_in_date = check_in_date;
    booking.check_out_date = check_out_date;

    // Print the booking details
    printf("Booking successful!\n");
    printf("Booking ID: %d\n", booking.booking_id);
    printf("Room Number: %d\n", booking.room_number);
    printf("Customer ID: %d\n", booking.customer_id);
    printf("Check-in Date: %d\n", booking.check_in_date);
    printf("Check-out Date: %d\n", booking.check_out_date);

    return 0;
}

// Function to check out a room
int check_out_room(struct Room *rooms, int room_number) {
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return -1;
    }

    if (rooms[room_number - 1].room_status == 0) {
        printf("Room is already empty.\n");
        return -1;
    }

    rooms[room_number - 1].room_status = 0;

    printf("Check-out successful!\n");

    return 0;
}

// Function to print the hotel rooms
void print_rooms(struct Room *rooms) {
    printf("Hotel Rooms:\n");
    printf("------------------------------------------------------------------------\n");
    printf("Room No.  Room Type  Room Price  Room Status\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%-9d", rooms[i].room_number);
        printf("%-11d", rooms[i].room_type);
        printf("%-11d", rooms[i].room_price);
        printf("%-11d\n", rooms[i].room_status);
    }
    printf("------------------------------------------------------------------------\n");
}

// Function to print the hotel customers
void print_customers(struct Customer *customers) {
    printf("Hotel Customers:\n");
    printf("------------------------------------------------------------------------\n");
    printf("Customer ID  Customer Name  Customer Address  Customer Phone  Customer Email\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        printf("%-13d", customers[i].customer_id);
        printf("%-15s", customers[i].customer_name);
        printf("%-20s", customers[i].customer_address);
        printf("%-15s", customers[i].customer_phone);
        printf("%-20s\n", customers[i].customer_email);
    }
    printf("------------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Initialize the hotel rooms
    struct Room rooms[MAX_ROOMS];
    initialize_rooms(rooms);

    // Initialize the hotel customers
    struct Customer customers[MAX_CUSTOMERS];
    initialize_customers(customers);

    // Print the hotel rooms
    print_rooms(rooms);

    // Print the hotel customers
    print_customers(customers);

    // Book a room
    book_room(rooms, 1, 1, 1, 10);

    // Check out a room
    check_out_room(rooms, 1);

    return 0;
}