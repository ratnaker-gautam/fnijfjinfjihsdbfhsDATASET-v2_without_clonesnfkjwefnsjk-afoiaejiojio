//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20
#define MIN_NIGHTS 1
#define MAX_NIGHTS 30

typedef struct {
    char name[50];
    char room_no[10];
    int check_in;
    int check_out;
    int nights;
} guest_t;

typedef struct {
    char name[20];
    int capacity;
    int occupied;
} room_t;

guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

void check_in(guest_t *g);
void check_out(guest_t *g);
void update_nights(guest_t *g);
void display_guests();
void display_rooms();

int main() {
    int i, j;

    // Initialize guests and rooms
    for (i = 0; i < MAX_GUESTS; i++) {
        strcpy(guests[i].name, "Unknown");
        guests[i].check_in = 0;
        guests[i].check_out = 0;
        guests[i].nights = 0;
    }

    for (j = 0; j < MAX_ROOMS; j++) {
        strcpy(rooms[j].name, "Unknown");
        rooms[j].capacity = 0;
        rooms[j].occupied = 0;
    }

    // Loop indefinitely
    while (1) {
        // Check-in guests
        for (i = 0; i < MAX_GUESTS; i++) {
            if (guests[i].check_in == 0) {
                check_in(&guests[i]);
            }
        }

        // Check-out guests
        for (i = 0; i < MAX_GUESTS; i++) {
            if (guests[i].check_out == 0) {
                check_out(&guests[i]);
            }
        }

        // Update nights stayed
        for (i = 0; i < MAX_GUESTS; i++) {
            if (guests[i].check_out == 0) {
                update_nights(&guests[i]);
            }
        }

        // Display guests and rooms
        display_guests();
        display_rooms();

        // Wait for input
        printf("Press enter to continue...");
        getchar();
    }

    return 0;
}

void check_in(guest_t *g) {
    int room_no;

    // Find available room
    for (room_no = 0; room_no < MAX_ROOMS; room_no++) {
        if (rooms[room_no].occupied == 0) {
            break;
        }
    }

    // Assign room to guest
    if (room_no == MAX_ROOMS) {
        printf("No available rooms! :(");
        return;
    }

    strcpy(g->room_no, rooms[room_no].name);
    rooms[room_no].occupied = 1;

    // Update check-in time
    g->check_in = time(NULL);
}

void check_out(guest_t *g) {
    int room_no;

    // Find assigned room
    for (room_no = 0; room_no < MAX_ROOMS; room_no++) {
        if (strcmp(rooms[room_no].name, g->room_no) == 0) {
            break;
        }
    }

    // Update check-out time
    g->check_out = time(NULL);

    // Update room availability
    rooms[room_no].occupied = 0;
}

void update_nights(guest_t *g) {
    g->nights = (g->check_out - g->check_in) + 1;
}

void display_guests() {
    int i;

    printf("Guests:\n");
    for (i = 0; i < MAX_GUESTS; i++) {
        printf("%d. %s (%s, %d-%d)\n", i + 1, guests[i].name, guests[i].room_no, guests[i].check_in, guests[i].check_out);
    }
}

void display_rooms() {
    int i;

    printf("Rooms:\n");
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("%d. %s (%d/%d)\n", i + 1, rooms[i].name, rooms[i].occupied, rooms[i].capacity);
    }
}