//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char id[20];
    char password[20];
    char type[20];
} user;

typedef struct {
    int room_number;
    char room_type[20];
    int price;
    int availability;
} room;

typedef struct {
    int booking_id;
    char customer_id[20];
    char room_number;
    char check_in[20];
    char check_out[20];
    int total_price;
} booking;

user users[100];
room rooms[100];
booking bookings[100];

int num_users = 0;
int num_rooms = 0;
int num_bookings = 0;

void add_user(user u) {
    users[num_users] = u;
    num_users++;
}

void add_room(room r) {
    rooms[num_rooms] = r;
    num_rooms++;
}

void add_booking(booking b) {
    bookings[num_bookings] = b;
    num_bookings++;
}

void print_users() {
    for (int i = 0; i < num_users; i++) {
        printf("Name: %s\n", users[i].name);
        printf("Address: %s\n", users[i].address);
        printf("Phone: %s\n", users[i].phone);
        printf("Email: %s\n", users[i].email);
        printf("ID: %s\n", users[i].id);
        printf("Password: %s\n", users[i].password);
        printf("Type: %s\n", users[i].type);
        printf("\n");
    }
}

void print_rooms() {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room Number: %d\n", rooms[i].room_number);
        printf("Room Type: %s\n", rooms[i].room_type);
        printf("Price: %d\n", rooms[i].price);
        printf("Availability: %d\n", rooms[i].availability);
        printf("\n");
    }
}

void print_bookings() {
    for (int i = 0; i < num_bookings; i++) {
        printf("Booking ID: %d\n", bookings[i].booking_id);
        printf("Customer ID: %s\n", bookings[i].customer_id);
        printf("Room Number: %d\n", bookings[i].room_number);
        printf("Check In: %s\n", bookings[i].check_in);
        printf("Check Out: %s\n", bookings[i].check_out);
        printf("Total Price: %d\n", bookings[i].total_price);
        printf("\n");
    }
}

int main() {
    // Add some users
    user u1 = {"John Doe", "123 Main Street", "555-1212", "john.doe@email.com", "johndoe", "password", "customer"};
    user u2 = {"Jane Doe", "456 Elm Street", "555-1213", "jane.doe@email.com", "janedoe", "password", "customer"};
    user u3 = {"Admin", "1 Admin Way", "555-1214", "admin@email.com", "admin", "password", "admin"};
    add_user(u1);
    add_user(u2);
    add_user(u3);

    // Add some rooms
    room r1 = {1, "Standard", 100, 1};
    room r2 = {2, "Deluxe", 150, 1};
    room r3 = {3, "Suite", 200, 1};
    add_room(r1);
    add_room(r2);
    add_room(r3);

    // Add some bookings
    booking b1 = {1, "johndoe", 1, "2023-06-01", "2023-06-07", 700};
    booking b2 = {2, "janedoe", 2, "2023-06-08", "2023-06-14", 1050};
    booking b3 = {3, "admin", 3, "2023-06-15", "2023-06-21", 1400};
    add_booking(b1);
    add_booking(b2);
    add_booking(b3);

    // Print the users, rooms, and bookings
    printf("Users:\n");
    print_users();
    printf("Rooms:\n");
    print_rooms();
    printf("Bookings:\n");
    print_bookings();

    return 0;
}