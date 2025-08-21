//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUEST_ROOMS 10

typedef struct Guest {
    char name[50];
    int room_num;
    char status;
} Guest;

Guest guests[MAX_GUEST_ROOMS];

void update_guest_status(int room_num, char status) {
    for (int i = 0; i < MAX_GUEST_ROOMS; i++) {
        if (guests[i].room_num == room_num) {
            guests[i].status = status;
            break;
        }
    }
}

int main() {
    // Initialize guests
    for (int i = 0; i < MAX_GUEST_ROOMS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_num = -1;
        guests[i].status = 'O';
    }

    // Create a sample guest
    Guest new_guest;
    strcpy(new_guest.name, "John Doe");
    new_guest.room_num = 101;
    new_guest.status = 'C';

    // Update the guest status
    update_guest_status(new_guest.room_num, 'H');

    // Print the updated guest status
    for (int i = 0; i < MAX_GUEST_ROOMS; i++) {
        if (guests[i].room_num == new_guest.room_num) {
            printf("Guest name: %s\n", guests[i].name);
            printf("Room number: %d\n", guests[i].room_num);
            printf("Status: %c\n", guests[i].status);
        }
    }

    return 0;
}