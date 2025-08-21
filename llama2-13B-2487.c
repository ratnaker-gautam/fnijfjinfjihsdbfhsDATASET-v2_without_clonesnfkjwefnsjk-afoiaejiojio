//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

typedef struct {
    char name[50];
    char room_num[5];
    int check_in;
    int check_out;
} guest_t;

typedef struct {
    char name[20];
    int capacity;
    int current_guests;
} room_t;

guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

void check_in(guest_t *g);
void check_out(guest_t *g);
void assign_room(guest_t *g, room_t *r);
void update_room(room_t *r, int c);

int main() {
    srand(time(NULL));

    // Initialize guest and room arrays
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_num[0] = '\0';
        guests[i].check_in = 0;
        guests[i].check_out = 0;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].capacity = 0;
        rooms[i].current_guests = 0;
    }

    // Generate random guests and rooms
    for (int i = 0; i < 50; i++) {
        guest_t *g = &guests[i];
        room_t *r = &rooms[i % MAX_ROOMS];

        sprintf(g->name, "Guest %d", i);
        sprintf(r->name, "Room %d", i);

        g->room_num[0] = r->name[0];

        // Assign random room to guest
        assign_room(g, r);

        // Update room capacity
        update_room(r, g->check_in);
    }

    // Print guests and their assigned rooms
    for (int i = 0; i < MAX_GUESTS; i++) {
        printf("Guest %d: %s\n", i, guests[i].name);
        printf("Room: %s\n", guests[i].room_num);
    }

    return 0;
}

void check_in(guest_t *g) {
    g->check_in = time(NULL);
}

void check_out(guest_t *g) {
    g->check_out = time(NULL);
}

void assign_room(guest_t *g, room_t *r) {
    int random = rand() % MAX_ROOMS;

    if (random == 0) {
        strcpy(g->room_num, "Luxury Suite");
    } else if (random == 1) {
        strcpy(g->room_num, "Executive Room");
    } else {
        strcpy(g->room_num, "Standard Room");
    }

    r->current_guests++;
}

void update_room(room_t *r, int c) {
    r->capacity -= c;

    if (r->capacity < 0) {
        r->capacity = 0;
    }
}