//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct guest {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    char check_in[20];
    char check_out[20];
    int room_number;
    int num_nights;
    float total_cost;
};

struct hotel {
    char name[50];
    char address[100];
    char phone[20];
    char email[50];
    int num_rooms;
    int num_guests;
    struct guest guests[100];
};

void add_guest(struct hotel *hotel, struct guest guest) {
    hotel->guests[hotel->num_guests] = guest;
    hotel->num_guests++;
}

void print_guest(struct guest guest) {
    printf("Name: %s\n", guest.name);
    printf("Address: %s\n", guest.address);
    printf("Phone: %s\n", guest.phone);
    printf("Email: %s\n", guest.email);
    printf("Check-in: %s\n", guest.check_in);
    printf("Check-out: %s\n", guest.check_out);
    printf("Room number: %d\n", guest.room_number);
    printf("Number of nights: %d\n", guest.num_nights);
    printf("Total cost: %.2f\n", guest.total_cost);
}

void print_hotel(struct hotel hotel) {
    printf("Name: %s\n", hotel.name);
    printf("Address: %s\n", hotel.address);
    printf("Phone: %s\n", hotel.phone);
    printf("Email: %s\n", hotel.email);
    printf("Number of rooms: %d\n", hotel.num_rooms);
    printf("Number of guests: %d\n", hotel.num_guests);
    for (int i = 0; i < hotel.num_guests; i++) {
        print_guest(hotel.guests[i]);
    }
}

int main() {
    struct guest guest1 = {
        .name = "John Doe",
        .address = "123 Main Street",
        .phone = "555-1212",
        .email = "johndoe@example.com",
        .check_in = "2023-01-01",
        .check_out = "2023-01-03",
        .room_number = 101,
        .num_nights = 2,
        .total_cost = 100.00
    };

    struct guest guest2 = {
        .name = "Jane Doe",
        .address = "456 Elm Street",
        .phone = "555-1213",
        .email = "janedoe@example.com",
        .check_in = "2023-01-02",
        .check_out = "2023-01-04",
        .room_number = 102,
        .num_nights = 3,
        .total_cost = 150.00
    };

    struct hotel hotel = {
        .name = "The Grand Hotel",
        .address = "789 Park Avenue",
        .phone = "555-1214",
        .email = "thegrandhotel@example.com",
        .num_rooms = 100,
        .num_guests = 0
    };

    add_guest(&hotel, guest1);
    add_guest(&hotel, guest2);

    print_hotel(hotel);

    return 0;
}