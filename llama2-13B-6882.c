//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 10

struct guest {
    char name[50];
    int arrival_date;
    int departure_date;
    int room_number;
};

struct room {
    char name[50];
    int capacity;
    int current_guests;
};

int main() {
    struct guest guests[MAX_GUESTS];
    struct room rooms[MAX_ROOMS];
    int i, j;

    // Initialize guests and rooms
    for (i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].arrival_date = 0;
        guests[i].departure_date = 0;
        guests[i].room_number = 0;
    }

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].capacity = 0;
        rooms[i].current_guests = 0;
    }

    // Add guests and assign rooms
    while (1) {
        printf("Welcome, brave knight! What is thy name and the date of thy arrival?\n");
        scanf("%s %d", guests[0].name, &guests[0].arrival_date);

        // Check if the date is valid
        if (guests[0].arrival_date > 0 && guests[0].arrival_date <= 31) {
            // Assign a room to the guest
            for (j = 0; j < MAX_ROOMS; j++) {
                if (rooms[j].capacity > 0) {
                    guests[0].room_number = j;
                    rooms[j].current_guests++;
                    break;
                }
            }

            // If no room is available, print an error message
            if (guests[0].room_number == 0) {
                printf("The castle is full! No rooms available.\n");
                continue;
            }

            // Print the assignment
            printf("Thou hast been assigned room %d, brave knight!\n", guests[0].room_number);
        } else {
            printf("Invalid date! Try again, knight.\n");
        }
    }

    // Print the list of guests and their room assignments
    printf("List of guests and their room assignments:\n");
    for (i = 0; i < MAX_GUESTS; i++) {
        printf("Guest %d: %s, room %d\n", i, guests[i].name, guests[i].room_number);
    }

    // Print the list of rooms and their current occupancy
    printf("List of rooms and their current occupancy:\n");
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s, occupancy %d\n", i, rooms[i].name, rooms[i].current_guests);
    }

    return 0;
}