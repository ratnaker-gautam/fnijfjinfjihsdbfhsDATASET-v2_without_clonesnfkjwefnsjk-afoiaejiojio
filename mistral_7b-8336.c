//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int room_number;
    int occupied;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; ++i) {
        rooms[i].occupied = 0;
    }
}

int find_available_room() {
    for (int i = 0; i < MAX_ROOMS; ++i) {
        if (!rooms[i].occupied) {
            rooms[i].occupied = 1;
            return i;
        }
    }
    return -1;
}

int main() {
    char name[MAX_NAME_LEN];
    int room_number;

    initialize_rooms();

    while (1) {
        printf("1. Reserve room\n");
        printf("2. Check out\n");
        printf("3. Quit\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your name: ");
                scanf("%s", name);
                room_number = find_available_room();
                if (room_number >= 0) {
                    strcpy(rooms[room_number].name, name);
                    printf("Room %d assigned to %s.\n", room_number, name);
                } else {
                    printf("No available rooms.\n");
                }
                break;
            case 2:
                printf("Enter the name of the guest to check out: ");
                scanf("%s", name);
                for (int i = 0; i < MAX_ROOMS; ++i) {
                    if (strlen(rooms[i].name) > 0 && strcmp(rooms[i].name, name) == 0) {
                        rooms[i].occupied = 0;
                        printf("Guest %s checked out of room %d.\n", name, i);
                        break;
                    }
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}