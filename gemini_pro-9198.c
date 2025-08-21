//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Hotel room structure
typedef struct room {
    int room_number;
    char *room_type;
    int capacity;
    float price;
    int availability;
} room;

// Hotel guest structure
typedef struct guest {
    char *name;
    char *address;
    char *phone_number;
    char *email;
    int num_nights;
    room *room;
} guest;

// Hotel reservation structure
typedef struct reservation {
    guest *guest;
    room *room;
    int check_in_date;
    int check_out_date;
    float total_price;
} reservation;

// Create a new room
room *create_room(int room_number, char *room_type, int capacity, float price, int availability) {
    room *new_room = malloc(sizeof(room));
    new_room->room_number = room_number;
    new_room->room_type = room_type;
    new_room->capacity = capacity;
    new_room->price = price;
    new_room->availability = availability;
    return new_room;
}

// Create a new guest
guest *create_guest(char *name, char *address, char *phone_number, char *email, int num_nights, room *room) {
    guest *new_guest = malloc(sizeof(guest));
    new_guest->name = name;
    new_guest->address = address;
    new_guest->phone_number = phone_number;
    new_guest->email = email;
    new_guest->num_nights = num_nights;
    new_guest->room = room;
    return new_guest;
}

// Create a new reservation
reservation *create_reservation(guest *guest, room *room, int check_in_date, int check_out_date, float total_price) {
    reservation *new_reservation = malloc(sizeof(reservation));
    new_reservation->guest = guest;
    new_reservation->room = room;
    new_reservation->check_in_date = check_in_date;
    new_reservation->check_out_date = check_out_date;
    new_reservation->total_price = total_price;
    return new_reservation;
}

// Print the room details
void print_room(room *room) {
    printf("Room Number: %d\n", room->room_number);
    printf("Room Type: %s\n", room->room_type);
    printf("Capacity: %d\n", room->capacity);
    printf("Price: %.2f\n", room->price);
    printf("Availability: %d\n", room->availability);
}

// Print the guest details
void print_guest(guest *guest) {
    printf("Name: %s\n", guest->name);
    printf("Address: %s\n", guest->address);
    printf("Phone Number: %s\n", guest->phone_number);
    printf("Email: %s\n", guest->email);
    printf("Number of Nights: %d\n", guest->num_nights);
    printf("Room: %d\n", guest->room->room_number);
}

// Print the reservation details
void print_reservation(reservation *reservation) {
    printf("Guest: %s\n", reservation->guest->name);
    printf("Room: %d\n", reservation->room->room_number);
    printf("Check-In Date: %d\n", reservation->check_in_date);
    printf("Check-Out Date: %d\n", reservation->check_out_date);
    printf("Total Price: %.2f\n", reservation->total_price);
}

// Main function
int main() {
    // Create a few rooms
    room *room1 = create_room(101, "Standard", 2, 100.00, 1);
    room *room2 = create_room(102, "Deluxe", 4, 150.00, 1);
    room *room3 = create_room(103, "Suite", 6, 200.00, 1);

    // Create a few guests
    guest *guest1 = create_guest("John Doe", "123 Main Street", "555-1212", "john.doe@email.com", 3, room1);
    guest *guest2 = create_guest("Jane Doe", "456 Elm Street", "555-1213", "jane.doe@email.com", 5, room2);
    guest *guest3 = create_guest("Bill Smith", "789 Oak Street", "555-1214", "bill.smith@email.com", 7, room3);

    // Create a few reservations
    reservation *reservation1 = create_reservation(guest1, room1, 20230301, 20230304, 300.00);
    reservation *reservation2 = create_reservation(guest2, room2, 20230305, 20230310, 750.00);
    reservation *reservation3 = create_reservation(guest3, room3, 20230311, 20230318, 1400.00);

    // Print the room details
    printf("Rooms:\n");
    print_room(room1);
    print_room(room2);
    print_room(room3);

    // Print the guest details
    printf("\nGuests:\n");
    print_guest(guest1);
    print_guest(guest2);
    print_guest(guest3);

    // Print the reservation details
    printf("\nReservations:\n");
    print_reservation(reservation1);
    print_reservation(reservation2);
    print_reservation(reservation3);

    return 0;
}