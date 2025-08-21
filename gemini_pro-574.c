//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000

typedef struct {
    int room_number;
    char name[50];
    char address[100];
    char phone_number[20];
    char email[50];
    int check_in_date;
    int check_out_date;
    int num_nights;
    float total_cost;
} guest;

typedef struct {
    int room_number;
    int is_occupied;
} room;

guest guests[MAX_GUESTS];
room rooms[MAX_ROOMS];

int num_guests = 0;
int num_rooms = 0;

void add_guest(guest new_guest) {
    guests[num_guests] = new_guest;
    num_guests++;
}

void add_room(room new_room) {
    rooms[num_rooms] = new_room;
    num_rooms++;
}

void print_guests() {
    for (int i = 0; i < num_guests; i++) {
        printf("Guest %d:\n", i + 1);
        printf("  Name: %s\n", guests[i].name);
        printf("  Address: %s\n", guests[i].address);
        printf("  Phone number: %s\n", guests[i].phone_number);
        printf("  Email: %s\n", guests[i].email);
        printf("  Check-in date: %d\n", guests[i].check_in_date);
        printf("  Check-out date: %d\n", guests[i].check_out_date);
        printf("  Number of nights: %d\n", guests[i].num_nights);
        printf("  Total cost: %.2f\n", guests[i].total_cost);
    }
}

void print_rooms() {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room %d:\n", i + 1);
        printf("  Room number: %d\n", rooms[i].room_number);
        printf("  Is occupied: %d\n", rooms[i].is_occupied);
    }
}

int main() {
    // Add some sample guests
    guest guest1 = {
        .room_number = 101,
        .name = "John Doe",
        .address = "123 Main Street",
        .phone_number = "555-1212",
        .email = "john.doe@example.com",
        .check_in_date = 20230101,
        .check_out_date = 20230103,
        .num_nights = 2,
        .total_cost = 100.00
    };
    add_guest(guest1);

    guest guest2 = {
        .room_number = 102,
        .name = "Jane Doe",
        .address = "456 Elm Street",
        .phone_number = "555-1213",
        .email = "jane.doe@example.com",
        .check_in_date = 20230102,
        .check_out_date = 20230104,
        .num_nights = 2,
        .total_cost = 120.00
    };
    add_guest(guest2);

    // Add some sample rooms
    room room1 = {
        .room_number = 101,
        .is_occupied = 1
    };
    add_room(room1);

    room room2 = {
        .room_number = 102,
        .is_occupied = 1
    };
    add_room(room2);

    // Print the guests and rooms
    print_guests();
    print_rooms();

    return 0;
}