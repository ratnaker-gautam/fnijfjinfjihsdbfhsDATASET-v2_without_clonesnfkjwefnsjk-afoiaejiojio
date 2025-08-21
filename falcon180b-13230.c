//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100

typedef struct {
    int room_number;
    char guest_name[30];
    int days_stayed;
} Guest;

void addGuest(Guest* guests, int num_guests, Guest new_guest) {
    int i;
    for (i = 0; i < num_guests; i++) {
        if (strcmp(guests[i].guest_name, new_guest.guest_name) == 0) {
            guests[i].days_stayed += new_guest.days_stayed;
            return;
        }
    }
    strcpy(guests[num_guests].guest_name, new_guest.guest_name);
    guests[num_guests].room_number = new_guest.room_number;
    guests[num_guests].days_stayed = new_guest.days_stayed;
    num_guests++;
}

void printGuests(Guest* guests, int num_guests) {
    int i;
    printf("Guest List:\n");
    for (i = 0; i < num_guests; i++) {
        printf("%s stayed in room %d for %d days\n", guests[i].guest_name, guests[i].room_number, guests[i].days_stayed);
    }
}

int main() {
    Guest guests[MAX_GUESTS];
    int num_guests = 0;

    Guest new_guest;
    strcpy(new_guest.guest_name, "John Smith");
    new_guest.room_number = 101;
    new_guest.days_stayed = 3;

    addGuest(guests, num_guests, new_guest);

    new_guest.guest_name[0] = '\0';
    new_guest.room_number = 102;
    new_guest.days_stayed = 5;

    addGuest(guests, num_guests, new_guest);

    printGuests(guests, num_guests);

    return 0;
}