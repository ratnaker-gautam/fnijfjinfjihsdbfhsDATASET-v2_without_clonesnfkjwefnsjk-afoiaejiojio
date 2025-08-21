//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct hotel {
    char name[100];
    int capacity;
};

struct guest {
    char name[100];
    char room[100];
    int checkin_date;
    int checkout_date;
};

void initialize_hotel(struct hotel *hotel) {
    strcpy(hotel->name, "My Hotel");
    hotel->capacity = 50;
}

void initialize_guest(struct guest *guest) {
    strcpy(guest->name, "John Doe");
    strcpy(guest->room, "Room 101");
    guest->checkin_date = 0;
    guest->checkout_date = 0;
}

void checkin(struct guest *guest, struct hotel *hotel) {
    guest->checkin_date = time(NULL);
    printf("Guest checked in: %s\n", guest->name);
}

void checkout(struct guest *guest, struct hotel *hotel) {
    guest->checkout_date = time(NULL);
    printf("Guest checked out: %s\n", guest->name);
}

int main() {
    struct hotel my_hotel;
    initialize_hotel(&my_hotel);

    struct guest my_guest;
    initialize_guest(&my_guest);

    checkin(&my_guest, &my_hotel);
    printf("Checkin time: %s\n", ctime(&my_guest.checkin_date));

    printf("Room: %s\n", my_guest.room);

    checkout(&my_guest, &my_hotel);
    printf("Checkout time: %s\n", ctime(&my_guest.checkout_date));

    return 0;
}