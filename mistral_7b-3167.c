//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 15

typedef struct Room {
    int room_number;
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    int is_occupied;
} Room;

void initialize_rooms(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        strcpy(rooms[i].name, "");
        strcpy(rooms[i].phone, "");
        rooms[i].is_occupied = 0;
    }
}

void check_in(Room* room, const char* name, const char* phone) {
    strcpy(room->name, name);
    strcpy(room->phone, phone);
    room->is_occupied = 1;
}

void check_out(Room* room) {
    strcpy(room->name, "");
    strcpy(room->phone, "");
    room->is_occupied = 0;
}

int find_available_room(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_occupied) {
            return i + 1;
        }
    }
    return -1;
}

int main() {
    Room rooms[MAX_ROOMS];
    int choice, room_number, is_available;
    char name[MAX_NAME_LEN], phone[MAX_PHONE_LEN][MAX_PHONE_LEN];

    initialize_rooms(rooms);

    while (1) {
        printf("\n1. Check In\n2. Check Out\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number: ");
                scanf("%d", &room_number);

                if (room_number < 1 || room_number > MAX_ROOMS) {
                    printf("Invalid room number.\n");
                    break;
                }

                printf("Enter guest name: ");
                scanf("%s", name);

                printf("Enter guest phone number: ");
                scanf("%s", phone);

                is_available = find_available_room(rooms);

                if (is_available == -1) {
                    printf("All rooms are occupied.\n");
                } else {
                    check_in(&rooms[is_available - 1], name, phone);
                    printf("Check-in successful.\n");
                }
                break;

            case 2:
                printf("Enter room number: ");
                scanf("%d", &room_number);

                if (room_number < 1 || room_number > MAX_ROOMS) {
                    printf("Invalid room number.\n");
                    break;
                }

                if (!rooms[room_number - 1].is_occupied) {
                    printf("This room is not occupied.\n");
                    break;
                }

                check_out(&rooms[room_number - 1]);
                printf("Check-out successful.\n");
                break;

            case 3:
                printf("Thank you for using our Hotel Management System.\n");
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}