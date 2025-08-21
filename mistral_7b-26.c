//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int room_number;
    int is_occupied;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "");
        rooms[i].room_number = i + 1;
        rooms[i].is_occupied = 0;
    }
}

int find_empty_room() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_occupied) {
            return i;
        }
    }
    return -1;
}

void check_in(char *name, int *room_number) {
    int empty_room = find_empty_room();
    if (empty_room == -1) {
        printf("All rooms are occupied.\n");
        return;
    }

    strcpy(rooms[empty_room].name, name);
    rooms[empty_room].is_occupied = 1;
    *room_number = rooms[empty_room].room_number;
}

void check_out(int room_number) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_number == room_number && rooms[i].is_occupied) {
            rooms[i].is_occupied = 0;
            strcpy(rooms[i].name, "");
            break;
        }
    }
}

int main() {
    int choice, room_number;
    char name[MAX_NAME_LENGTH];

    initialize_rooms();

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your name: ");
                scanf("%s", name);
                check_in(name, &room_number);
                printf("You have been assigned room number %d.\n", room_number);
                break;
            case 2:
                printf("Enter room number: ");
                scanf("%d", &room_number);
                check_out(room_number);
                printf("Check out successful.\n");
                break;
            case 3:
                printf("Thank you for staying with us.\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}