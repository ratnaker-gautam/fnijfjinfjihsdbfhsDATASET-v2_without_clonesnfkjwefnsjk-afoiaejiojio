//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct room {
    int room_number;
    char room_type;
    float price;
    int availability;
};

struct booking {
    int booking_id;
    char customer_name[50];
    char check_in_date[11];
    char check_out_date[11];
    int room_number;
};

struct hotel {
    char hotel_name[50];
    char address[100];
    char phone_number[15];
    int num_rooms;
    struct room *rooms;
    int num_bookings;
    struct booking *bookings;
};

void print_room(struct room *room) {
    printf("Room Number: %d\n", room->room_number);
    printf("Room Type: %c\n", room->room_type);
    printf("Price: %.2f\n", room->price);
    printf("Availability: %d\n\n", room->availability);
}

void print_booking(struct booking *booking) {
    printf("Booking ID: %d\n", booking->booking_id);
    printf("Customer Name: %s\n", booking->customer_name);
    printf("Check-In Date: %s\n", booking->check_in_date);
    printf("Check-Out Date: %s\n", booking->check_out_date);
    printf("Room Number: %d\n\n", booking->room_number);
}

void print_hotel(struct hotel *hotel) {
    printf("Hotel Name: %s\n", hotel->hotel_name);
    printf("Address: %s\n", hotel->address);
    printf("Phone Number: %s\n", hotel->phone_number);
    printf("Number of Rooms: %d\n\n", hotel->num_rooms);

    for (int i = 0; i < hotel->num_rooms; i++) {
        print_room(&hotel->rooms[i]);
    }

    for (int i = 0; i < hotel->num_bookings; i++) {
        print_booking(&hotel->bookings[i]);
    }
}

int main() {
    struct room rooms[] = {
        {101, 'S', 100.00, 1},
        {102, 'D', 150.00, 1},
        {103, 'T', 200.00, 1},
        {104, 'Q', 250.00, 1},
        {105, 'K', 300.00, 1}
    };

    struct booking bookings[] = {
        {1, "John Smith", "2023-03-01", "2023-03-03", 101},
        {2, "Jane Doe", "2023-03-05", "2023-03-07", 102},
        {3, "Bill Jones", "2023-03-10", "2023-03-12", 103},
        {4, "Mary Johnson", "2023-03-15", "2023-03-17", 104},
        {5, "Bob Brown", "2023-03-20", "2023-03-22", 105}
    };

    struct hotel hotel = {
        "The Grand Hotel",
        "123 Main Street, Anytown, CA 12345",
        "555-1212",
        5,
        rooms,
        5,
        bookings
    };

    printf("Welcome to The Grand Hotel!\n\n");
    print_hotel(&hotel);

    return 0;
}