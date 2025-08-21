//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_ROOM_TYPES 10
#define MAX_ROOM_NAMES 50

typedef struct {
    int id;
    char name[MAX_ROOM_NAMES];
    int type;
    int occupied;
    int price;
} Room;

typedef struct {
    char name[MAX_ROOM_NAMES];
    int num_rooms;
    int num_available_rooms;
    int num_occupied_rooms;
} Hotel;

int main() {
    Hotel hotel;
    Room rooms[MAX_ROOMS];
    int i, j, choice;

    strcpy(hotel.name, "The Grand Hotel");
    hotel.num_rooms = 50;
    hotel.num_available_rooms = 50;
    hotel.num_occupied_rooms = 0;

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].id = i + 1;
        rooms[i].type = 1;
        rooms[i].occupied = 0;
        rooms[i].price = 100;
    }

    while (1) {
        printf("\n\nWelcome to %s\n", hotel.name);
        printf("1. Book a room\n2. Check availability\n3. Check occupancy\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter your name:\n");
            scanf("%s", &rooms[0].name);
            rooms[0].occupied = 1;
            hotel.num_available_rooms--;
            hotel.num_occupied_rooms++;
            printf("You have booked Room %d\n", rooms[0].id);
            break;
        case 2:
            printf("There are %d rooms available\n", hotel.num_available_rooms);
            break;
        case 3:
            printf("There are %d rooms occupied\n", hotel.num_occupied_rooms);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}