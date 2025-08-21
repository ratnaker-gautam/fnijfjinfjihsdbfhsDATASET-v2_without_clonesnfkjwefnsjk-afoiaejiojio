//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct room {
    int room_number;
    char *room_type;
    float room_price;
    int room_availability;
};

struct booking {
    int booking_id;
    char *customer_name;
    char *customer_email;
    char *customer_phone;
    int room_number;
    char *check_in_date;
    char *check_out_date;
    float total_price;
};

struct hotel {
    char *hotel_name;
    char *hotel_address;
    char *hotel_phone;
    char *hotel_email;
    struct room *rooms;
    int num_rooms;
    struct booking *bookings;
    int num_bookings;
};

struct hotel *create_hotel(char *hotel_name, char *hotel_address, char *hotel_phone, char *hotel_email) {
    struct hotel *hotel = (struct hotel *)malloc(sizeof(struct hotel));
    hotel->hotel_name = hotel_name;
    hotel->hotel_address = hotel_address;
    hotel->hotel_phone = hotel_phone;
    hotel->hotel_email = hotel_email;
    hotel->rooms = NULL;
    hotel->num_rooms = 0;
    hotel->bookings = NULL;
    hotel->num_bookings = 0;
    return hotel;
}

void add_room(struct hotel *hotel, int room_number, char *room_type, float room_price) {
    struct room *new_room = (struct room *)malloc(sizeof(struct room));
    new_room->room_number = room_number;
    new_room->room_type = room_type;
    new_room->room_price = room_price;
    new_room->room_availability = 1;
    hotel->rooms = (struct room *)realloc(hotel->rooms, (hotel->num_rooms + 1) * sizeof(struct room));
    hotel->rooms[hotel->num_rooms] = *new_room;
    hotel->num_rooms++;
}

void add_booking(struct hotel *hotel, int booking_id, char *customer_name, char *customer_email, char *customer_phone, int room_number, char *check_in_date, char *check_out_date) {
    struct booking *new_booking = (struct booking *)malloc(sizeof(struct booking));
    new_booking->booking_id = booking_id;
    new_booking->customer_name = customer_name;
    new_booking->customer_email = customer_email;
    new_booking->customer_phone = customer_phone;
    new_booking->room_number = room_number;
    new_booking->check_in_date = check_in_date;
    new_booking->check_out_date = check_out_date;
    new_booking->total_price = 0;
    hotel->bookings = (struct booking *)realloc(hotel->bookings, (hotel->num_bookings + 1) * sizeof(struct booking));
    hotel->bookings[hotel->num_bookings] = *new_booking;
    hotel->num_bookings++;
}

void print_hotel_info(struct hotel *hotel) {
    printf("Hotel Name: %s\n", hotel->hotel_name);
    printf("Hotel Address: %s\n", hotel->hotel_address);
    printf("Hotel Phone: %s\n", hotel->hotel_phone);
    printf("Hotel Email: %s\n", hotel->hotel_email);
    printf("Number of Rooms: %d\n", hotel->num_rooms);
    for (int i = 0; i < hotel->num_rooms; i++) {
        printf("Room %d:\n", hotel->rooms[i].room_number);
        printf("Room Type: %s\n", hotel->rooms[i].room_type);
        printf("Room Price: %.2f\n", hotel->rooms[i].room_price);
        printf("Room Availability: %d\n", hotel->rooms[i].room_availability);
    }
    printf("Number of Bookings: %d\n", hotel->num_bookings);
    for (int i = 0; i < hotel->num_bookings; i++) {
        printf("Booking %d:\n", hotel->bookings[i].booking_id);
        printf("Customer Name: %s\n", hotel->bookings[i].customer_name);
        printf("Customer Email: %s\n", hotel->bookings[i].customer_email);
        printf("Customer Phone: %s\n", hotel->bookings[i].customer_phone);
        printf("Room Number: %d\n", hotel->bookings[i].room_number);
        printf("Check-In Date: %s\n", hotel->bookings[i].check_in_date);
        printf("Check-Out Date: %s\n", hotel->bookings[i].check_out_date);
        printf("Total Price: %.2f\n", hotel->bookings[i].total_price);
    }
}

int main() {
    struct hotel *hotel = create_hotel("The Grand Hotel", "123 Main Street", "555-1212", "info@grandhotel.com");
    add_room(hotel, 101, "Standard Room", 100.00);
    add_room(hotel, 102, "Deluxe Room", 150.00);
    add_room(hotel, 103, "Suite", 200.00);
    add_booking(hotel, 1, "John Doe", "john.doe@example.com", "555-1212", 101, "2023-03-01", "2023-03-03");
    add_booking(hotel, 2, "Jane Doe", "jane.doe@example.com", "555-1213", 102, "2023-03-04", "2023-03-06");
    print_hotel_info(hotel);
    return 0;
}