//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 10

typedef struct {
    char name[50];
    char room_number[10];
    int check_in_time;
    int check_out_time;
    float total_amount;
} guest_t;

typedef struct {
    char name[50];
    int capacity;
    int current_guests;
} room_t;

void init_guests(guest_t** guests) {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i] = (guest_t*) malloc(sizeof(guest_t));
        strcpy(guests[i]->name, "Unknown Guest");
        guests[i]->room_number[0] = '\0';
        guests[i]->check_in_time = 0;
        guests[i]->check_out_time = 0;
        guests[i]->total_amount = 0.0;
    }
}

void init_rooms(room_t** rooms) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i] = (room_t*) malloc(sizeof(room_t));
        strcpy(rooms[i]->name, "Unknown Room");
        rooms[i]->capacity = 0;
        rooms[i]->current_guests = 0;
    }
}

void check_in(guest_t* guest, room_t* room) {
    if (room->capacity > room->current_guests) {
        strcpy(guest->room_number, room->name);
        room->current_guests++;
        guest->check_in_time = clock();
    } else {
        printf("Sorry, no more rooms available!\n");
    }
}

void check_out(guest_t* guest) {
    if (guest->check_out_time > 0) {
        guest->total_amount += (clock() - guest->check_in_time);
        guest->check_out_time = 0;
    } else {
        printf("You haven't checked in yet!\n");
    }
}

void print_bill(guest_t* guest) {
    printf("Name: %s\n", guest->name);
    printf("Room: %s\n", guest->room_number);
    printf("Check-in time: %d\n", guest->check_in_time);
    printf("Check-out time: %d\n", guest->check_out_time);
    printf("Total amount: %f\n", guest->total_amount);
}

int main() {
    guest_t* guests[MAX_GUESTS];
    room_t* rooms[MAX_ROOMS];

    init_guests(guests);
    init_rooms(rooms);

    for (int i = 0; i < MAX_GUESTS; i++) {
        guest_t* guest = guests[i];
        room_t* room = rooms[rand() % MAX_ROOMS];
        check_in(guest, room);
    }

    for (int i = 0; i < MAX_GUESTS; i++) {
        guest_t* guest = guests[i];
        check_out(guest);
    }

    for (int i = 0; i < MAX_GUESTS; i++) {
        guest_t* guest = guests[i];
        print_bill(guest);
    }

    return 0;
}