//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: systematic
// Hotel Management System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_NAME 50
#define MAX_GUESTS 100

typedef struct {
    char name[MAX_NAME];
    int room_number;
    time_t check_in;
    time_t check_out;
} Guest;

typedef struct {
    int room_number;
    int capacity;
    int occupied;
} Room;

typedef struct {
    Guest guests[MAX_GUESTS];
    Room rooms[10];
    int num_guests;
    int num_rooms;
} Hotel;

void init_hotel(Hotel *hotel) {
    hotel->num_guests = 0;
    hotel->num_rooms = 0;
    for (int i = 0; i < 10; i++) {
        hotel->rooms[i].room_number = i + 1;
        hotel->rooms[i].capacity = 2;
        hotel->rooms[i].occupied = 0;
    }
}

void add_guest(Hotel *hotel, char *name, int room_number) {
    if (hotel->num_guests < MAX_GUESTS) {
        strcpy(hotel->guests[hotel->num_guests].name, name);
        hotel->guests[hotel->num_guests].room_number = room_number;
        hotel->guests[hotel->num_guests].check_in = time(NULL);
        hotel->guests[hotel->num_guests].check_out = 0;
        hotel->num_guests++;
        hotel->rooms[room_number - 1].occupied++;
    }
}

void remove_guest(Hotel *hotel, int guest_id) {
    if (guest_id < hotel->num_guests) {
        hotel->guests[guest_id].check_out = time(NULL);
        hotel->rooms[hotel->guests[guest_id].room_number - 1].occupied--;
    }
}

void print_guests(Hotel *hotel) {
    printf("Guest List:\n");
    for (int i = 0; i < hotel->num_guests; i++) {
        printf("%s (Room %d)\n", hotel->guests[i].name, hotel->guests[i].room_number);
    }
}

void print_rooms(Hotel *hotel) {
    printf("Room List:\n");
    for (int i = 0; i < hotel->num_rooms; i++) {
        printf("Room %d: %d/%d occupied\n", hotel->rooms[i].room_number, hotel->rooms[i].occupied, hotel->rooms[i].capacity);
    }
}

int main() {
    Hotel hotel;
    init_hotel(&hotel);

    add_guest(&hotel, "John Doe", 1);
    add_guest(&hotel, "Jane Doe", 2);
    add_guest(&hotel, "Bob Smith", 3);
    add_guest(&hotel, "Alice Johnson", 4);
    add_guest(&hotel, "Mike Brown", 5);

    print_guests(&hotel);
    print_rooms(&hotel);

    remove_guest(&hotel, 3);
    remove_guest(&hotel, 2);

    print_guests(&hotel);
    print_rooms(&hotel);

    return 0;
}