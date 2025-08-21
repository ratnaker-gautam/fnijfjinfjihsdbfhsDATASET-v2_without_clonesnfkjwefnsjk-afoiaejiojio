//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50
#define MAX_DAYS 30

typedef struct {
    char name[MAX_NAME_LEN];
    int room_number;
    int days_stay;
} Guest;

typedef struct {
    int is_occupied;
    Guest guest;
} Room;

Room rooms[MAX_ROOMS];

void init_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].is_occupied = 0;
    }
}

int find_available_room() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_occupied) {
            return i;
        }
    }
    return -1;
}

void add_guest(char* name, int room_number, int days_stay) {
    int available_room = find_available_room();
    if (available_room == -1) {
        printf("No available rooms.\n");
        return;
    }

    strcpy(rooms[available_room].guest.name, name);
    rooms[available_room].guest.room_number = room_number;
    rooms[available_room].guest.days_stay = days_stay;
    rooms[available_room].is_occupied = 1;
}

void print_bill(int room_number) {
    if (rooms[room_number].is_occupied) {
        printf("Name: %s\n", rooms[room_number].guest.name);
        printf("Room Number: %d\n", rooms[room_number].guest.room_number);
        printf("Days Stay: %d\n", rooms[room_number].guest.days_stay);
        printf("Total Bill: %d\n", calculate_bill(rooms[room_number].guest.days_stay));
    } else {
        printf("Room %d is not occupied.\n", room_number);
    }
}

int calculate_bill(int days_stay) {
    return 50 * days_stay;
}

int main() {
    init_rooms();

    add_guest("John Doe", 1, 5);
    add_guest("Jane Smith", 2, 7);

    print_bill(1);
    print_bill(2);
    print_bill(3);

    return 0;
}