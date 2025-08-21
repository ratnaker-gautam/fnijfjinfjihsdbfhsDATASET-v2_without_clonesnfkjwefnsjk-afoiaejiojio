//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROOMS 10
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    int room_number;
} Customer;

typedef struct {
    char name[50];
    bool is_occupied;
} Room;

typedef struct {
    int capacity;
    int current_customers;
    Room rooms[MAX_ROOMS];
} Hotel;

void print_hotel(const Hotel* hotel) {
    printf("Hotel Details\n");
    printf("Capacity: %d\n", hotel->capacity);
    printf("Occupied Rooms: %d\n", hotel->current_customers);
    for (int i = 0; i < hotel->capacity; i++) {
        printf("Room %d: %s\n", i, hotel->rooms[i].name);
    }
}

void print_customer(const Customer* customer) {
    printf("Customer Details\n");
    printf("Name: %s\n", customer->name);
    printf("Room Number: %d\n", customer->room_number);
}

void add_customer(Hotel* hotel, const char* name) {
    if (hotel->current_customers >= MAX_CUSTOMERS) {
        printf("Hotel is full. Cannot add more customers.\n");
        return;
    }
    Room* room = &hotel->rooms[hotel->current_customers];
    room->is_occupied = true;
    strcpy(room->name, name);
    hotel->current_customers++;
}

void remove_customer(Hotel* hotel, int room_number) {
    for (int i = 0; i < hotel->capacity; i++) {
        if (strcmp(hotel->rooms[i].name, "Room ") == 0) {
            strcpy(hotel->rooms[i].name, "Available");
        }
    }
}

int main() {
    Hotel hotel;
    hotel.capacity = 10;
    hotel.current_customers = 0;

    add_customer(&hotel, "John Doe");
    add_customer(&hotel, "Jane Smith");
    add_customer(&hotel, "Bob Johnson");

    printf("\nHotel Details:\n");
    print_hotel(&hotel);

    remove_customer(&hotel, 1);

    printf("\nHotel Details after removing customer from Room 1:\n");
    print_hotel(&hotel);

    return 0;
}