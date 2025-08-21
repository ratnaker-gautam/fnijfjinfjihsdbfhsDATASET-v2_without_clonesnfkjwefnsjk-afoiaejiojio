//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct hotel {
    char name[50];
    char address[100];
    int num_rooms;
    int num_guests;
    struct room *rooms;
} hotel;

typedef struct room {
    int number;
    int capacity;
    int price;
    int occupied;
} room;

void print_hotel(hotel *h) {
    printf("Hotel %s\n", h->name);
    printf("Address: %s\n", h->address);
    printf("Number of rooms: %d\n", h->num_rooms);
    printf("Number of guests: %d\n", h->num_guests);
    for (int i = 0; i < h->num_rooms; i++) {
        print_room(&h->rooms[i]);
    }
}

void print_room(room *r) {
    printf("Room %d\n", r->number);
    printf("Capacity: %d\n", r->capacity);
    printf("Price: %d\n", r->price);
    printf("Occupied: %d\n", r->occupied);
}

int main() {
    hotel h;
    strcpy(h.name, "The Grand Hotel");
    strcpy(h.address, "123 Main Street");
    h.num_rooms = 100;
    h.num_guests = 50;
    h.rooms = malloc(sizeof(room) * h.num_rooms);
    for (int i = 0; i < h.num_rooms; i++) {
        h.rooms[i].number = i + 1;
        h.rooms[i].capacity = 2;
        h.rooms[i].price = 100;
        h.rooms[i].occupied = 0;
    }

    print_hotel(&h);

    return 0;
}