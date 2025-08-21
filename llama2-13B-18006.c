//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

struct guest {
    char name[50];
    char email[50];
    int checkin;
    int checkout;
    int room_id;
};

struct room {
    char name[50];
    int capacity;
    int available;
    struct guest *guests;
};

struct hotel {
    char name[50];
    int num_rooms;
    struct room rooms[MAX_ROOMS];
};

void init_hotel(struct hotel *hotel) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].available = hotel->rooms[i].capacity;
    }
}

void add_guest(struct hotel *hotel, struct guest *guest) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (hotel->rooms[i].available > 0) {
            guest->room_id = i;
            hotel->rooms[i].available--;
            break;
        }
    }
}

void check_in(struct hotel *hotel, struct guest *guest) {
    guest->checkin = clock();
}

void check_out(struct hotel *hotel, struct guest *guest) {
    guest->checkout = clock();
    if (guest->checkout > guest->checkin) {
        int days = (guest->checkout - guest->checkin) / (60 * 60 * 24);
        printf("Guest %s stayed for %d days\n", guest->name, days);
    }
}

void display_guests(struct hotel *hotel) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (hotel->rooms[i].available > 0) {
            printf("Room %d: %d available\n", i, hotel->rooms[i].available);
        }
    }
}

int main() {
    struct hotel hotel;
    struct guest guest;

    init_hotel(&hotel);

    guest.name[0] = 'J';
    guest.email[0] = 'j';
    guest.checkin = clock();
    add_guest(&hotel, &guest);

    guest.name[0] = 'S';
    guest.email[0] = 's';
    guest.checkin = clock();
    add_guest(&hotel, &guest);

    display_guests(&hotel);

    return 0;
}