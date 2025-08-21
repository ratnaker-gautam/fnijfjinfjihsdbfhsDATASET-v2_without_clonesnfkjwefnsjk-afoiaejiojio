//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 50

typedef struct {
    char name[50];
    char room_number[10];
    int check_in_time;
    int check_out_time;
    int bill_amount;
} guest_t;

typedef struct {
    char name[50];
    int capacity;
    int current_occupancy;
} room_t;

int main() {
    // Initialize guest and room arrays
    guest_t guests[MAX_GUESTS];
    room_t rooms[MAX_ROOMS];

    // Generate random guest data
    for (int i = 0; i < MAX_GUESTS; i++) {
        sprintf(guests[i].name, "Guest %d", i + 1);
        guests[i].check_in_time = (int)(time(NULL) % 24 * 60 * 60);
        guests[i].check_out_time = guests[i].check_in_time + (int)(random() % 24 * 60 * 60);
        guests[i].bill_amount = (int)(random() % 1000);
    }

    // Generate random room data
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(rooms[i].name, "Room %d", i + 1);
        rooms[i].capacity = (int)(random() % 10) + 1;
        rooms[i].current_occupancy = 0;
    }

    // Assign guests to rooms
    for (int i = 0; i < MAX_GUESTS; i++) {
        int random_room = (int)(random() % MAX_ROOMS);
        while (rooms[random_room].current_occupancy == rooms[random_room].capacity) {
            random_room = (int)(random() % MAX_ROOMS);
        }
        guests[i].room_number[0] = rooms[random_room].name;
        rooms[random_room].current_occupancy++;
    }

    // Print guest and room information
    for (int i = 0; i < MAX_GUESTS; i++) {
        printf("Guest %d: %s, check-in time: %d, check-out time: %d, bill amount: %d\n", i + 1, guests[i].name, guests[i].check_in_time, guests[i].check_out_time, guests[i].bill_amount);
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s, capacity: %d, current occupancy: %d\n", i + 1, rooms[i].name, rooms[i].capacity, rooms[i].current_occupancy);
    }

    return 0;
}