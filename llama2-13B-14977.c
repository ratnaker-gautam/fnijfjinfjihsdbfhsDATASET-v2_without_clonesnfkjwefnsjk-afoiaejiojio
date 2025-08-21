//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HOTEL_NAME "Crazy Castle Hotel"
#define MAX_ROOMS 100
#define MAX_GUESTS 500

typedef struct {
    char name[50];
    char room_num[10];
    int check_in_time;
    int check_out_time;
    int status;
} guest_t;

typedef struct {
    char name[50];
    int num_guests;
    int available_rooms;
} room_t;

// Global variables
guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

void init_rooms(void);
void check_in(int room_num, int check_in_time);
void check_out(int room_num, int check_out_time);
void update_status(int room_num, int status);
void display_rooms(void);
void display_guests(void);

int main(void) {
    srand(time(NULL));

    // Initialize rooms
    init_rooms();

    // Display rooms and guests
    display_rooms();
    display_guests();

    // Loop forever
    while (1) {
        // Wait for guest to check in
        int room_num = rand() % MAX_ROOMS;
        int check_in_time = rand() % 24 * 60;
        check_in(room_num, check_in_time);

        // Wait for guest to check out
        room_num = rand() % MAX_ROOMS;
        check_out(room_num, rand() % 24 * 60);

        // Update room status
        update_status(room_num, rand() % 2);

        // Display rooms and guests
        display_rooms();
        display_guests();
    }

    return 0;
}

// Functions

void init_rooms(void) {
    int i;

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].num_guests = 0;
        rooms[i].available_rooms = 1;
    }
}

void check_in(int room_num, int check_in_time) {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].status == 0) {
            strcpy(guests[i].room_num, room_num);
            guests[i].check_in_time = check_in_time;
            guests[i].status = 1;
            rooms[room_num].num_guests++;
            break;
        }
    }
}

void check_out(int room_num, int check_out_time) {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_num[0] == room_num) {
            guests[i].status = 0;
            guests[i].check_out_time = check_out_time;
            break;
        }
    }
}

void update_status(int room_num, int status) {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_num[0] == room_num) {
            guests[i].status = status;
            break;
        }
    }
}

void display_rooms(void) {
    int i;

    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].available_rooms > 0) {
            printf("%d: %s (%d available)\n", i, rooms[i].name, rooms[i].available_rooms);
        }
    }
}

void display_guests(void) {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].status == 1) {
            printf("%d: %s (check-in: %d, check-out: %d)\n", i, guests[i].name, guests[i].check_in_time, guests[i].check_out_time);
        }
    }
}