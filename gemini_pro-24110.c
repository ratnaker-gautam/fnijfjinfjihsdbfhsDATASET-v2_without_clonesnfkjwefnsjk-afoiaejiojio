//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct room {
    int number;
    char type;
    int capacity;
    float price;
    int availability;
} room;

typedef struct booking {
    int booking_id;
    char customer_name[50];
    char customer_contact[20];
    char check_in[11];
    char check_out[11];
    int num_rooms;
    room *rooms;
    float total_price;
} booking;

// Function to initialize the hotel rooms
void initialize_rooms(room *rooms, int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        rooms[i].number = i + 1;
        rooms[i].type = 'S';
        rooms[i].capacity = 2;
        rooms[i].price = 100.0;
        rooms[i].availability = 1;
    }
}

// Function to display the hotel rooms
void display_rooms(room *rooms, int num_rooms) {
    printf("Hotel Rooms:\n");
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("| Room Number | Room Type | Capacity | Price | Availability |\n");
    printf("----------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < num_rooms; i++) {
        printf("| %d\t\t     | %c\t\t| %d\t\t| %.2f\t| %d\t   |\n", rooms[i].number, rooms[i].type, rooms[i].capacity, rooms[i].price, rooms[i].availability);
    }
    printf("----------------------------------------------------------------------------------------------------\n");
}

// Function to book a room
booking* book_room(room *rooms, int num_rooms) {
    booking *new_booking = (booking*)malloc(sizeof(booking));

    // Get the customer details
    printf("Enter your name: ");
    scanf("%s", new_booking->customer_name);

    printf("Enter your contact number: ");
    scanf("%s", new_booking->customer_contact);

    // Get the check-in and check-out dates
    printf("Enter check-in date (yyyy-mm-dd): ");
    scanf("%s", new_booking->check_in);

    printf("Enter check-out date (yyyy-mm-dd): ");
    scanf("%s", new_booking->check_out);

    // Get the number of rooms to be booked
    printf("Enter the number of rooms to be booked: ");
    scanf("%d", &new_booking->num_rooms);

    // Allocate memory for the rooms array
    new_booking->rooms = (room*)malloc(new_booking->num_rooms * sizeof(room));

    // Get the room numbers to be booked
    for (int i = 0; i < new_booking->num_rooms; i++) {
        printf("Enter room number %d: ", i + 1);
        scanf("%d", &new_booking->rooms[i].number);
    }

    // Calculate the total price of the booking
    new_booking->total_price = 0.0;
    for (int i = 0; i < new_booking->num_rooms; i++) {
        new_booking->total_price += rooms[new_booking->rooms[i].number - 1].price;
    }

    // Return the new booking
    return new_booking;
}

// Function to cancel a booking
void cancel_booking(booking *booking) {
    // Free the memory allocated for the rooms array
    free(booking->rooms);

    // Free the memory allocated for the booking
    free(booking);
}

// Function to display the booking details
void display_booking(booking *booking) {
    printf("Booking Details:\n");
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("| Booking ID | Customer Name | Customer Contact | Check-In | Check-Out | Number of Rooms | Total Price |\n");
    printf("----------------------------------------------------------------------------------------------------\n");
    printf("| %d\t\t| %s\t\t| %s\t\t| %s\t| %s\t| %d\t\t   | %.2f\t|\n", booking->booking_id, booking->customer_name, booking->customer_contact, booking->check_in, booking->check_out, booking->num_rooms, booking->total_price);
    printf("----------------------------------------------------------------------------------------------------\n");
}

int main() {
    // Initialize the hotel rooms
    room rooms[10];
    initialize_rooms(rooms, 10);

    // Display the hotel rooms
    display_rooms(rooms, 10);

    // Book a room
    booking *new_booking = book_room(rooms, 10);

    // Display the booking details
    display_booking(new_booking);

    // Cancel the booking
    cancel_booking(new_booking);

    return 0;
}