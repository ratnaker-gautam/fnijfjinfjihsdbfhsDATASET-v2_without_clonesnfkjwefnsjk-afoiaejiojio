//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HOTEL_NAME "Retro Palace"
#define NUM_ROOMS 50
#define ROOM_RATE 100

// Structure to hold room information
typedef struct {
    char name[20];
    int num_guests;
    int rate;
} room_info;

// Array to store room information
room_info rooms[NUM_ROOMS];

// Function to set room information
void set_room_info(int room_num, char *name, int num_guests, int rate) {
    strcpy(rooms[room_num].name, name);
    rooms[room_num].num_guests = num_guests;
    rooms[room_num].rate = rate;
}

// Function to check availability of rooms
int check_availability(int num_guests) {
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].num_guests < rooms[i].rate) {
            return 1; // Room available
        }
    }
    return 0; // No rooms available
}

// Function to book a room
void book_room(int room_num) {
    rooms[room_num].num_guests += 1;
    printf("Room %d has been booked for %d guests\n", room_num, rooms[room_num].num_guests);
}

// Function to check out of a room
void check_out(int room_num) {
    rooms[room_num].num_guests -= 1;
    printf("Room %d has been checked out\n", room_num);
}

// Function to display room information
void display_rooms() {
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        printf("%d. %s (%d guests, %d rate)\n", i+1, rooms[i].name, rooms[i].num_guests, rooms[i].rate);
    }
}

int main() {
    // Set up room information
    set_room_info(1, "Single", 1, 100);
    set_room_info(2, "Double", 2, 200);
    set_room_info(3, "Suite", 4, 300);

    // Check availability of rooms
    if (check_availability(2)) {
        book_room(2);
        printf("Room 2 has been booked for 2 guests\n");
    } else {
        printf("No rooms available\n");
    }

    display_rooms();

    return 0;
}