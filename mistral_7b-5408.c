//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 30
#define MAX_GUESTS_PER_ROOM 2

// Room structure definition
typedef struct {
    int room_number;
    char guest_names[MAX_ROOMS][MAX_GUESTS_PER_ROOM][MAX_NAME_LENGTH];
    int is_occupied;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        strcpy(rooms[i].guest_names[0], "");
        strcpy(rooms[i].guest_names[1], "");
        rooms[i].is_occupied = 0;
    }
}

void print_room_details(Room room) {
    printf("Room Number: %d\n", room.room_number);
    printf("Guest Names: \n");

    for (int i = 0; i < MAX_GUESTS_PER_ROOM; i++) {
        if (strlen(rooms[room.room_number - 1].guest_names[i]) > 0) {
            printf("%s\n", rooms[room.room_number - 1].guest_names[i]);
        }
    }

    if (!rooms[room.room_number - 1].is_occupied) {
        printf("Room is vacant.\n");
    }
}

void book_room(int room_number, char name1[], char name2[]) {
    if ((room_number < 1) || (room_number > MAX_ROOMS) || (rooms[room_number - 1].is_occupied)) {
        printf("Error: Room not available.\n");
        return;
    }

    strcpy(rooms[room_number - 1].guest_names[0], name1);
    strcpy(rooms[room_number - 1].guest_names[1], name2);
    rooms[room_number - 1].is_occupied = 1;
}

int main() {
    initialize_rooms();
    int choice, room_number;
    char name1[MAX_NAME_LENGTH], name2[MAX_NAME_LENGTH];

    while (1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Book a Room\n");
        printf("2. View Room Details\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number: ");
                scanf("%d", &room_number);
                printf("Enter first guest name: ");
                scanf("%s", name1);
                printf("Enter second guest name: ");
                scanf("%s", name2);
                book_room(room_number, name1, name2);
                break;

            case 2:
                printf("Enter room number: ");
                scanf("%d", &room_number);
                print_room_details(rooms[room_number - 1]);
                break;

            case 3:
                printf("Exiting the system...\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}