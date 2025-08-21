//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

typedef struct {
    char name[50];
    char room_num[10];
    int check_in_time;
    int check_out_time;
    int status;
} guest_t;

typedef struct {
    char name[20];
    int num_guests;
} room_t;

guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

void init_guests() {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        strcpy(guests[i].name, "Anonymous");
        guests[i].room_num[0] = '\0';
        guests[i].check_in_time = 0;
        guests[i].check_out_time = 0;
        guests[i].status = 0;
    }
}

void init_rooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "Room #");
        rooms[i].num_guests = 0;
    }
}

void check_in(int guest_num) {
    int room_num = rand() % MAX_ROOMS;
    strcpy(guests[guest_num].room_num, rooms[room_num].name);
    guests[guest_num].check_in_time = time(NULL);
}

void check_out(int guest_num) {
    guests[guest_num].check_out_time = time(NULL);
}

void update_status() {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].check_out_time > 0) {
            guests[i].status = 2; // 2 = checked out
        } else if (guests[i].check_in_time > 0 && guests[i].check_out_time <= 0) {
            guests[i].status = 1; // 1 = checked in
        } else {
            guests[i].status = 0; // 0 = not checked in or out
        }
    }
}

int main() {
    srand(time(NULL));
    init_guests();
    init_rooms();

    while (1) {
        int guest_num = rand() % MAX_GUESTS;
        check_in(guest_num);
        update_status();

        // Display the current status of each guest
        int i;
        for (i = 0; i < MAX_GUESTS; i++) {
            printf("%d: %s (%s) - %s\n", i, guests[i].name, guests[i].room_num,
                   guests[i].status == 1 ? "checked in" : guests[i].status == 2 ? "checked out" : "not checked in or out");
        }

        // Add some randomness to the system
        int random_event = rand() % 3;
        switch (random_event) {
            case 0: // Room change
                int new_room_num = rand() % MAX_ROOMS;
                strcpy(guests[guest_num].room_num, rooms[new_room_num].name);
                break;
            case 1: // Late check-in
                guests[guest_num].check_in_time = time(NULL) + 30;
                break;
            case 2: // Early check-out
                guests[guest_num].check_out_time = time(NULL) - 30;
                break;
        }
    }

    return 0;
}