//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a room
struct Room {
    char name[20];
    int floor;
    int size;
    int num_doors;
    int num_windows;
    int num_monsters;
};

// Function to generate a random room
struct Room generate_room() {
    struct Room room;

    // Generate a random name for the room
    strcpy(room.name, "Haunted Room ");
    room.name[7] = '0' + (rand() % 10);

    // Generate a random floor for the room
    room.floor = rand() % 5 + 1;

    // Generate a random size for the room
    room.size = rand() % 10 + 1;

    // Generate a random number of doors for the room
    room.num_doors = rand() % 5 + 1;

    // Generate a random number of windows for the room
    room.num_windows = rand() % 3 + 1;

    // Generate a random number of monsters for the room
    room.num_monsters = rand() % 10 + 1;

    return room;
}

// Function to simulate a visit to a room
void visit_room(struct Room room) {
    printf("You are in the %s room.\n", room.name);
    printf("There are %d monsters lurking in this room.\n", room.num_monsters);
    printf("There are %d doors and %d windows.\n", room.num_doors, room.num_windows);
    printf("You can go left, right, forward, or back.\n");
    printf("Enter your choice: ");
    char choice;
    scanf("%c", &choice);

    switch (choice) {
        case 'l':
            if (room.num_doors > 0) {
                printf("You go through the door.\n");
                room.num_doors--;
                printf("You are now in the %s room.\n", room.name);
                visit_room(room);
            } else {
                printf("There are no doors on this side of the room.\n");
            }
            break;
        case 'r':
            if (room.num_doors > 0) {
                printf("You go through the door.\n");
                room.num_doors--;
                printf("You are now in the %s room.\n", room.name);
                visit_room(room);
            } else {
                printf("There are no doors on this side of the room.\n");
            }
            break;
        case 'f':
            printf("You go forward.\n");
            if (room.num_windows > 0) {
                printf("You go through the window.\n");
                room.num_windows--;
                printf("You are now in the %s room.\n", room.name);
                visit_room(room);
            } else {
                printf("There are no windows on this side of the room.\n");
            }
            break;
        case 'b':
            printf("You go back.\n");
            printf("You are now in the %s room.\n", room.name);
            visit_room(room);
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }
}

int main() {
    struct Room first_room = generate_room();
    visit_room(first_room);
    return 0;
}