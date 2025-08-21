//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HOTEL_NAME "Retro Inn"
#define NUM_ROOMS 50
#define ROOM_RATE 100

struct room {
    char name[20];
    int num_guests;
    int arrived_time;
};

struct guest {
    char name[20];
    int room_number;
    int checked_in_time;
};

int main() {
    // Initialize hotel data
    struct room rooms[NUM_ROOMS];
    for (int i = 0; i < NUM_ROOMS; i++) {
        strcpy(rooms[i].name, "Room ");
        rooms[i].num_guests = 0;
        rooms[i].arrived_time = 0;
    }

    struct guest guests[10];
    for (int i = 0; i < 10; i++) {
        strcpy(guests[i].name, "Guest ");
        guests[i].room_number = 0;
        guests[i].checked_in_time = 0;
    }

    // Main hotel loop
    while (1) {
        // Display hotel information
        printf("Welcome to the %s!", HOTEL_NAME);
        for (int i = 0; i < NUM_ROOMS; i++) {
            printf("Room %d: %s\n", i, rooms[i].name);
        }

        // Handle incoming reservations
        printf("Do you have a reservation? (y/n): ");
        char reservation = getchar();
        if (reservation == 'y') {
            int room_number;
            printf("Enter room number: ");
            scanf("%d", &room_number);
            if (room_number < 0 || room_number >= NUM_ROOMS) {
                printf("Invalid room number! Try again.\n");
                continue;
            }
            struct room *room = &rooms[room_number];
            room->num_guests++;
            printf("Room %d is now occupied by %d guests.\n", room_number, room->num_guests);
        }

        // Handle check-ins and check-outs
        for (int i = 0; i < NUM_ROOMS; i++) {
            struct room *room = &rooms[i];
            if (room->num_guests > 0) {
                int guest_count = room->num_guests;
                for (int j = 0; j < guest_count; j++) {
                    struct guest *guest = &guests[j];
                    if (guest->room_number == i) {
                        guest->checked_in_time = time(NULL);
                        printf("Guest %d has checked in to Room %d.\n", j + 1, i + 1);
                        break;
                    }
                }
            }
        }

        // Handle billing
        for (int i = 0; i < NUM_ROOMS; i++) {
            struct room *room = &rooms[i];
            if (room->num_guests > 0) {
                int guest_count = room->num_guests;
                for (int j = 0; j < guest_count; j++) {
                    struct guest *guest = &guests[j];
                    if (guest->room_number == i) {
                        int stay_days = (guest->checked_in_time > 0) ? (time(NULL) - guest->checked_in_time) / 86400 : 1;
                        int total_charge = stay_days * ROOM_RATE;
                        printf("Charging %d for %d days in Room %d: %d\n", guest->name, stay_days, i + 1, total_charge);
                        guest->checked_in_time = 0;
                    }
                }
            }
        }

        // Display current hotel status
        for (int i = 0; i < NUM_ROOMS; i++) {
            struct room *room = &rooms[i];
            if (room->num_guests > 0) {
                printf("Room %d: %d guests\n", i + 1, room->num_guests);
            }
        }

        // Ask user to continue or quit
        printf("Do you want to continue? (y/n): ");
        char continue_flag = getchar();
        if (continue_flag == 'n') {
            break;
        }
    }

    return 0;
}