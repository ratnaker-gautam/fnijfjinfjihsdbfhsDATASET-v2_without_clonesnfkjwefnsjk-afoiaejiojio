//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50
#define MAX_NUM_GUESTS 5

typedef struct {
    int room_number;
    char name[MAX_NAME_LENGTH][MAX_NUM_GUESTS][MAX_NAME_LENGTH];
    int num_guests;
} Room;

void initialize_rooms(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].num_guests = 0;
    }
}

void add_guest(Room *room, char name[MAX_NAME_LENGTH], int num_nights) {
    if (room->num_guests < MAX_NUM_GUESTS) {
        strcpy(room->name[room->num_guests][0], name);
        room->num_guests++;
        printf("Guest %s added to room %d for %d nights.\n", name, room->room_number, num_nights);
    } else {
        printf("Room %d is full. Cannot add guest %s.\n", room->room_number, name);
    }
}

void print_room_info(Room room) {
    printf("Room %d:\n", room.room_number);
    printf("Guests:\n");
    for (int i = 0; i < room.num_guests; i++) {
        printf("- %s\n", room.name[i][0]);
    }
    printf("Total number of guests: %d\n", room.num_guests);
}

int main() {
    Room rooms[MAX_ROOMS];
    initialize_rooms(rooms);

    char name[MAX_NAME_LENGTH];
    int room_number, num_nights;

    for (int i = 0; i < 5; i++) {
        printf("Enter room number: ");
        scanf("%d", &room_number);

        Room *selected_room = NULL;
        for (int j = 0; j < MAX_ROOMS; j++) {
            if (rooms[j].room_number == room_number) {
                selected_room = &rooms[j];
                break;
            }
        }

        if (selected_room == NULL) {
            printf("Room %d not found.\n", room_number);
            continue;
        }

        printf("Enter guest name: ");
        scanf("%s", name);

        printf("Enter number of nights: ");
        scanf("%d", &num_nights);

        add_guest(selected_room, name, num_nights);
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].num_guests > 0) {
            print_room_info(rooms[i]);
        }
    }

    return 0;
}