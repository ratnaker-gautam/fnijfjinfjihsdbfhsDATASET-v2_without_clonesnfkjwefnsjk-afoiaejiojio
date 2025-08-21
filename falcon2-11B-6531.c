//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <string.h>

typedef struct room_t {
    char name[20];
    char status[20];
    int num_of_beds;
} Room;

typedef struct guest_t {
    char name[20];
    int check_in_date;
    int check_out_date;
    Room room;
} Guest;

void print_room_list(Room* rooms, int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room %d: %s (%s)\n", i + 1, rooms[i].name, rooms[i].status);
    }
}

void print_guest_list(Guest* guests, int num_guests) {
    for (int i = 0; i < num_guests; i++) {
        printf("Guest %d: %s\n", i + 1, guests[i].name);
    }
}

int main() {
    Room rooms[5];
    Guest guests[10];

    // Initialize rooms
    strcpy(rooms[0].name, "Room 1");
    strcpy(rooms[0].status, "Available");
    rooms[0].num_of_beds = 2;

    strcpy(rooms[1].name, "Room 2");
    strcpy(rooms[1].status, "Available");
    rooms[1].num_of_beds = 1;

    strcpy(rooms[2].name, "Room 3");
    strcpy(rooms[2].status, "Occupied");
    rooms[2].num_of_beds = 2;

    strcpy(rooms[3].name, "Room 4");
    strcpy(rooms[3].status, "Available");
    rooms[3].num_of_beds = 1;

    strcpy(rooms[4].name, "Room 5");
    strcpy(rooms[4].status, "Available");
    rooms[4].num_of_beds = 2;

    // Initialize guests
    strcpy(guests[0].name, "Guest 1");
    guests[0].check_in_date = 1;
    guests[0].check_out_date = 7;
    strcpy(guests[0].room.name, "Room 1");

    strcpy(guests[1].name, "Guest 2");
    guests[1].check_in_date = 2;
    guests[1].check_out_date = 6;
    strcpy(guests[1].room.name, "Room 2");

    strcpy(guests[2].name, "Guest 3");
    guests[2].check_in_date = 3;
    guests[2].check_out_date = 5;
    strcpy(guests[2].room.name, "Room 3");

    strcpy(guests[3].name, "Guest 4");
    guests[3].check_in_date = 4;
    guests[3].check_out_date = 4;
    strcpy(guests[3].room.name, "Room 4");

    strcpy(guests[4].name, "Guest 5");
    guests[4].check_in_date = 5;
    guests[4].check_out_date = 3;
    strcpy(guests[4].room.name, "Room 5");

    strcpy(guests[5].name, "Guest 6");
    guests[5].check_in_date = 6;
    guests[5].check_out_date = 2;
    strcpy(guests[5].room.name, "Room 5");

    strcpy(guests[6].name, "Guest 7");
    guests[6].check_in_date = 7;
    guests[6].check_out_date = 1;
    strcpy(guests[6].room.name, "Room 1");

    strcpy(guests[7].name, "Guest 8");
    guests[7].check_in_date = 8;
    guests[7].check_out_date = 8;
    strcpy(guests[7].room.name, "Room 4");

    strcpy(guests[8].name, "Guest 9");
    guests[8].check_in_date = 9;
    guests[8].check_out_date = 9;
    strcpy(guests[8].room.name, "Room 3");

    strcpy(guests[9].name, "Guest 10");
    guests[9].check_in_date = 10;
    guests[9].check_out_date = 10;
    strcpy(guests[9].room.name, "Room 2");

    // Print room list
    printf("Room List:\n");
    print_room_list(rooms, 5);

    // Print guest list
    printf("Guest List:\n");
    print_guest_list(guests, 10);

    return 0;
}