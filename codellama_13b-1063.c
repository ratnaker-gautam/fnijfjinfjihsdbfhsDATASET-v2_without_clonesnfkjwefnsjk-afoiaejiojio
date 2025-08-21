//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: real-life
// hotel_management_system.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 30
#define MAX_ROOMS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int room_number;
    time_t checkin_time;
    time_t checkout_time;
} Guest;

typedef struct {
    int room_number;
    int is_occupied;
} Room;

void print_menu();
void book_room(Guest *guest, Room *rooms);
void check_in(Guest *guest, Room *rooms);
void check_out(Guest *guest, Room *rooms);
void print_room_status(Room *rooms);

int main() {
    Guest guest;
    Room rooms[MAX_ROOMS];
    int choice;

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_occupied = 0;
    }

    print_menu();

    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                book_room(&guest, rooms);
                break;
            case 2:
                check_in(&guest, rooms);
                break;
            case 3:
                check_out(&guest, rooms);
                break;
            case 4:
                print_room_status(rooms);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
                break;
        }
    }

    return 0;
}

void print_menu() {
    printf("\nHotel Management System\n");
    printf("1. Book a room\n");
    printf("2. Check in\n");
    printf("3. Check out\n");
    printf("4. Print room status\n");
    printf("5. Exit\n");
}

void book_room(Guest *guest, Room *rooms) {
    int room_number;

    printf("Enter room number: ");
    scanf("%d", &room_number);

    if (rooms[room_number - 1].is_occupied) {
        printf("Room is already occupied\n");
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guest->name);

    rooms[room_number - 1].is_occupied = 1;
    guest->room_number = room_number;
}

void check_in(Guest *guest, Room *rooms) {
    int room_number;

    printf("Enter room number: ");
    scanf("%d", &room_number);

    if (!rooms[room_number - 1].is_occupied) {
        printf("Room is not occupied\n");
        return;
    }

    rooms[room_number - 1].is_occupied = 1;
    guest->room_number = room_number;
    guest->checkin_time = time(NULL);
}

void check_out(Guest *guest, Room *rooms) {
    int room_number;

    printf("Enter room number: ");
    scanf("%d", &room_number);

    if (!rooms[room_number - 1].is_occupied) {
        printf("Room is not occupied\n");
        return;
    }

    rooms[room_number - 1].is_occupied = 0;
    guest->room_number = 0;
    guest->checkout_time = time(NULL);
}

void print_room_status(Room *rooms) {
    printf("Room Status:\n");

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].is_occupied) {
            printf("Room %d: Occupied\n", rooms[i].room_number);
        } else {
            printf("Room %d: Vacant\n", rooms[i].room_number);
        }
    }
}