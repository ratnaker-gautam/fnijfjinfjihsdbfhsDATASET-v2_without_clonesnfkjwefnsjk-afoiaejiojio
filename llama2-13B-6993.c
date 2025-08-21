//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 10

typedef struct {
    char name[50];
    char room_num[5];
    int check_in_time;
    int check_out_time;
    int bill_amount;
} guest_t;

typedef struct {
    char room_name[20];
    int num_guests;
    int available;
} room_t;

void init_guests(guest_t* guests) {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        strcpy(guests[i].name, "Guest");
        guests[i].room_num[0] = '\0';
        guests[i].check_in_time = time(NULL);
        guests[i].check_out_time = 0;
        guests[i].bill_amount = 0;
    }
}

void init_rooms(room_t* rooms) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].room_name, "Room");
        rooms[i].num_guests = 0;
        rooms[i].available = 1;
    }
}

void add_guest(guest_t* guests, int num_guests, char* name) {
    int i;
    for (i = 0; i < num_guests; i++) {
        if (strcmp(name, guests[i].name) == 0) {
            printf("Error: Duplicate guest name\n");
            return;
        }
    }
    strcpy(guests[i].name, name);
    guests[i].room_num[0] = '\0';
    guests[i].check_in_time = time(NULL);
    guests[i].check_out_time = 0;
    guests[i].bill_amount = 0;
    i++;
}

void assign_room(room_t* rooms, int num_rooms, char* room_name) {
    int i;
    for (i = 0; i < num_rooms; i++) {
        if (strcmp(room_name, rooms[i].room_name) == 0) {
            break;
        }
    }
    if (i == num_rooms) {
        printf("Error: No such room\n");
        return;
    }
    rooms[i].num_guests++;
}

void check_out(guest_t* guests, int num_guests, char* name) {
    int i;
    for (i = 0; i < num_guests; i++) {
        if (strcmp(name, guests[i].name) == 0) {
            guests[i].check_out_time = time(NULL);
            guests[i].bill_amount = calculate_bill(guests[i].check_in_time, guests[i].check_out_time);
            break;
        }
    }
}

int calculate_bill(int check_in_time, int check_out_time) {
    int bill_amount = 0;
    int days = (check_out_time - check_in_time) / 86400;
    if (days > 0) {
        bill_amount = days * 100;
    }
    return bill_amount;
}

int main() {
    guest_t guests[MAX_GUESTS];
    room_t rooms[MAX_ROOMS];
    int num_guests = 0;
    int num_rooms = 0;

    init_guests(guests);
    init_rooms(rooms);

    char name[50];
    int num_rooms_requested;

    while (1) {
        printf("Welcome to the C Hotel Management System!\n");
        printf("Please enter the name of a guest: ");
        fgets(name, 50, stdin);
        add_guest(guests, num_guests, name);

        printf("Please enter the number of rooms requested: ");
        scanf("%d", &num_rooms_requested);
        assign_room(rooms, num_rooms, name);

        num_rooms += num_rooms_requested;

        if (num_rooms == MAX_ROOMS) {
            printf("Sorry, no more rooms available\n");
        }

        check_out(guests, num_guests, name);

        printf("Guests: ");
        for (int i = 0; i < num_guests; i++) {
            printf("%s (%d-%d) %d\n", guests[i].name, guests[i].check_in_time, guests[i].check_out_time, guests[i].bill_amount);
        }

        printf("Rooms: ");
        for (int i = 0; i < num_rooms; i++) {
            printf("%s (%d guests)\n", rooms[i].room_name, rooms[i].num_guests);
        }

        if (num_guests == 0 && num_rooms == 0) {
            break;
        }
    }

    return 0;
}