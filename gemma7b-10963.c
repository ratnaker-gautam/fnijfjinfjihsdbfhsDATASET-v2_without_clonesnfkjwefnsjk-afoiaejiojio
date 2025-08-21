//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 2

typedef struct Room {
    int room_number;
    char status;
    char guest_name[MAX_GUESTS];
    int num_guests;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].status = 'O';
        rooms[i].num_guests = 0;
        rooms[i].guest_name[0] = '\0';
    }
}

void check_in(char *guest_name, int num_guests) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].status == 'O' && rooms[i].num_guests < MAX_GUESTS) {
            rooms[i].guest_name[0] = guest_name[0];
            rooms[i].num_guests = num_guests;
            rooms[i].status = 'B';
            printf("Room No. %d has been booked.\n", rooms[i].room_number);
            return;
        }
    }

    printf("No rooms available.\n");
}

void check_out(char *guest_name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(rooms[i].guest_name, guest_name) == 0) {
            rooms[i].status = 'O';
            rooms[i].num_guests = 0;
            rooms[i].guest_name[0] = '\0';
            printf("Room No. %d has been released.\n", rooms[i].room_number);
            return;
        }
    }

    printf("Guest not found.\n");
}

int main() {
    initialize_rooms();

    char guest_name[MAX_GUESTS];
    int num_guests;

    printf("Enter guest name: ");
    scanf("%s", guest_name);

    printf("Enter number of guests: ");
    scanf("%d", &num_guests);

    check_in(guest_name, num_guests);

    printf("Enter guest name: ");
    scanf("%s", guest_name);

    check_out(guest_name);

    return 0;
}