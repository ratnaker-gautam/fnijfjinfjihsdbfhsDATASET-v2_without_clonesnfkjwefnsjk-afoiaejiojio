//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20
#define MIN_NIGHTS 1
#define MAX_NIGHTS 30

typedef struct {
    int id;
    char name[20];
    char email[50];
    int checkin_date;
    int checkout_date;
    int num_nights;
    int room_id;
} guest_t;

typedef struct {
    int id;
    char name[20];
    int capacity;
    int num_guests;
} room_t;

guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

void init_guests();
void init_rooms();
void check_availability();
void reserve_room();
void check_out();
void print_guest_list();
void print_room_list();

int main() {
    srand(time(NULL));

    init_guests();
    init_rooms();

    while (1) {
        check_availability();
        reserve_room();
    }

    return 0;
}

void init_guests() {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].id = i + 1;
        guests[i].name[0] = '\0';
        guests[i].email[0] = '\0';
        guests[i].checkin_date = rand() % 365;
        guests[i].checkout_date = guests[i].checkin_date + MIN_NIGHTS + rand() % (MAX_NIGHTS - MIN_NIGHTS);
        guests[i].num_nights = rand() % (MAX_NIGHTS - MIN_NIGHTS) + 1;
        guests[i].room_id = -1;
    }
}

void init_rooms() {
    int i;

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].id = i + 1;
        rooms[i].name[0] = '\0';
        rooms[i].capacity = rand() % 10 + 1;
        rooms[i].num_guests = 0;
    }
}

void check_availability() {
    int i, j;

    for (i = 0; i < MAX_GUESTS; i++) {
        for (j = 0; j < MAX_ROOMS; j++) {
            if (rooms[j].capacity > 0 && guests[i].room_id == j) {
                continue;
            }

            if (rooms[j].num_guests < rooms[j].capacity) {
                guests[i].room_id = j;
                rooms[j].num_guests++;
                break;
            }
        }
    }
}

void reserve_room() {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_id == -1) {
            continue;
        }

        check_out();
        guests[i].room_id = -1;
        rooms[guests[i].room_id].num_guests--;
        break;
    }
}

void check_out() {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].room_id != -1) {
            continue;
        }

        guests[i].checkout_date = guests[i].checkin_date + guests[i].num_nights;
        guests[i].num_nights = 0;
        rooms[guests[i].room_id].num_guests++;
        break;
    }
}

void print_guest_list() {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        printf("%d. %s (%s) - Checkin: %d, Checkout: %d, Nights: %d\n",
            i + 1, guests[i].name, guests[i].email, guests[i].checkin_date, guests[i].checkout_date, guests[i].num_nights);
    }
}

void print_room_list() {
    int i;

    for (i = 0; i < MAX_ROOMS; i++) {
        printf("%d. %s - Capacity: %d, Occupied: %d\n",
            i + 1, rooms[i].name, rooms[i].capacity, rooms[i].num_guests);
    }
}