//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 10
#define MIN_NIGHTS 1

typedef struct {
    char name[50];
    char room_number[10];
    int check_in;
    int check_out;
    int nights;
} guest_t;

typedef struct {
    char name[50];
    int capacity;
    int available;
} room_t;

void initialize_guests(guest_t *guests, int max_guests);
void initialize_rooms(room_t *rooms, int max_rooms);
void check_in(guest_t *guests, int max_guests);
void check_out(guest_t *guests, int max_guests);
void update_availability(room_t *rooms, int max_rooms);
void print_guest_list(guest_t *guests, int max_guests);
void print_room_list(room_t *rooms, int max_rooms);

int main() {
    int i, j;
    guest_t guests[MAX_GUESTS];
    room_t rooms[MAX_ROOMS];

    // Initialize guests
    initialize_guests(guests, MAX_GUESTS);

    // Initialize rooms
    initialize_rooms(rooms, MAX_ROOMS);

    // Check-in guests
    check_in(guests, MAX_GUESTS);

    // Update availability of rooms
    update_availability(rooms, MAX_ROOMS);

    // Print guest list
    print_guest_list(guests, MAX_GUESTS);

    // Print room list
    print_room_list(rooms, MAX_ROOMS);

    return 0;
}

void initialize_guests(guest_t *guests, int max_guests) {
    int i;

    for (i = 0; i < max_guests; i++) {
        strcpy(guests[i].name, "Unnamed Guest");
        guests[i].check_in = 0;
        guests[i].check_out = 0;
        guests[i].nights = 0;
    }
}

void initialize_rooms(room_t *rooms, int max_rooms) {
    int i;

    for (i = 0; i < max_rooms; i++) {
        strcpy(rooms[i].name, "Unnamed Room");
        rooms[i].capacity = 0;
        rooms[i].available = 0;
    }
}

void check_in(guest_t *guests, int max_guests) {
    int i;

    for (i = 0; i < max_guests; i++) {
        if (guests[i].name[0] != '\0') {
            guests[i].check_in = clock();
            guests[i].nights++;
        }
    }
}

void check_out(guest_t *guests, int max_guests) {
    int i;

    for (i = 0; i < max_guests; i++) {
        if (guests[i].name[0] != '\0') {
            guests[i].check_out = clock();
            guests[i].nights--;
        }
    }
}

void update_availability(room_t *rooms, int max_rooms) {
    int i;

    for (i = 0; i < max_rooms; i++) {
        if (rooms[i].available > 0) {
            rooms[i].available--;
        }
    }
}

void print_guest_list(guest_t *guests, int max_guests) {
    int i;

    for (i = 0; i < max_guests; i++) {
        if (guests[i].name[0] != '\0') {
            printf("%d: %s (%d nights)\n", guests[i].check_in, guests[i].name, guests[i].nights);
        }
    }
}

void print_room_list(room_t *rooms, int max_rooms) {
    int i;

    for (i = 0; i < max_rooms; i++) {
        if (rooms[i].available > 0) {
            printf("%d: %s (%d available)\n", rooms[i].name, rooms[i].name, rooms[i].available);
        }
    }
}