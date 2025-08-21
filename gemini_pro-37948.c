//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct room {
    int number;
    char type;
    float rate;
    int occupied;
} room;

typedef struct hotel {
    char name[50];
    room rooms[100];
    int num_rooms;
} hotel;

void print_room(room r) {
    printf("Room %d: %c, $%.2f/night, %s\n", r.number, r.type, r.rate, r.occupied ? "Occupied" : "Vacant");
}

void print_hotel(hotel h) {
    printf("Hotel: %s\n", h.name);
    for (int i = 0; i < h.num_rooms; i++) {
        print_room(h.rooms[i]);
    }
}

int main() {
    hotel h = {
        .name = "The Baskerville Hotel",
        .num_rooms = 10,
        .rooms = {
            { .number = 1, .type = 'S', .rate = 100.00, .occupied = 0 },
            { .number = 2, .type = 'D', .rate = 150.00, .occupied = 1 },
            { .number = 3, .type = 'S', .rate = 100.00, .occupied = 0 },
            { .number = 4, .type = 'D', .rate = 150.00, .occupied = 0 },
            { .number = 5, .type = 'S', .rate = 100.00, .occupied = 1 },
            { .number = 6, .type = 'D', .rate = 150.00, .occupied = 0 },
            { .number = 7, .type = 'S', .rate = 100.00, .occupied = 0 },
            { .number = 8, .type = 'D', .rate = 150.00, .occupied = 0 },
            { .number = 9, .type = 'S', .rate = 100.00, .occupied = 0 },
            { .number = 10, .type = 'D', .rate = 150.00, .occupied = 0 },
        }
    };

    printf("Welcome to %s!\n", h.name);

    int choice;
    do {
        printf("1. Print hotel information\n");
        printf("2. Check room availability\n");
        printf("3. Book a room\n");
        printf("4. Check out of a room\n");
        printf("5. Quit\n");
        printf("> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                print_hotel(h);
                break;
            case 2:
                int room_number;
                printf("Enter room number: ");
                scanf("%d", &room_number);

                room r = h.rooms[room_number - 1];
                print_room(r);
                break;
            case 3:
                int type;
                printf("Enter room type (S for single, D for double): ");
                scanf(" %c", &type);

                int i;
                for (i = 0; i < h.num_rooms; i++) {
                    if (h.rooms[i].type == type && !h.rooms[i].occupied) {
                        break;
                    }
                }

                if (i == h.num_rooms) {
                    printf("No rooms of that type are available.\n");
                } else {
                    h.rooms[i].occupied = 1;
                    printf("Room %d booked.\n", h.rooms[i].number);
                }
                break;
            case 4:
                printf("Enter room number: ");
                scanf("%d", &room_number);

                r = h.rooms[room_number - 1];
                if (!r.occupied) {
                    printf("Room %d is already vacant.\n", r.number);
                } else {
                    r.occupied = 0;
                    printf("Room %d checked out.\n", r.number);
                }
                break;
            case 5:
                printf("Thank you for staying at %s!\n", h.name);
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}