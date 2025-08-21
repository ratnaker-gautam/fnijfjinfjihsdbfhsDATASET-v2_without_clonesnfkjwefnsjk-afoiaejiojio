//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char name[20];
    char description[100];
    int has_item;
} Room;

typedef struct {
    char name[20];
} Item;

void initializeRooms(Room rooms[MAX_ROOMS]) {
    strcpy(rooms[0].name, "Living Room");
    strcpy(rooms[0].description, "A cozy living room with a warm fireplace.");
    rooms[0].has_item = 1;

    strcpy(rooms[1].name, "Kitchen");
    strcpy(rooms[1].description, "An old-fashioned kitchen with a sweet smell of cookies.");
    rooms[1].has_item = 0;

    strcpy(rooms[2].name, "Library");
    strcpy(rooms[2].description, "A dusty library filled with countless books.");
    rooms[2].has_item = 1;

    strcpy(rooms[3].name, "Garden");
    strcpy(rooms[3].description, "A beautiful garden with colorful flowers and butterflies.");
    rooms[3].has_item = 0;

    strcpy(rooms[4].name, "Attic");
    strcpy(rooms[4].description, "A mysterious attic filled with old toys and forgotten memories.");
    rooms[4].has_item = 1;
}

void exploreRoom(Room room) {
    printf("You enter the %s.\n", room.name);
    printf("%s\n", room.description);
    if (room.has_item) {
        printf("You notice something shiny on the floor...\n");
        printf("You found a magical charm!\n");
    } else {
        printf("The room is empty; nothing to collect.\n");
    }
    printf("\n");
}

int main() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);

    char choice[10];
    int room_index = 0;

    printf("Welcome to the Peaceful Haunted House Simulator!\n");
    printf("You can explore the following rooms:\n");

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d. %s\n", i + 1, rooms[i].name);
    }

    while (1) {
        printf("\nWhich room would you like to explore? (1-%d, or type 'exit' to leave): ", MAX_ROOMS);
        fgets(choice, sizeof(choice), stdin);

        // Remove newline character from input
        size_t ln = strlen(choice) - 1;
        if (*choice && choice[ln] == '\n') {
            choice[ln] = '\0';
        }

        if (strcmp(choice, "exit") == 0) {
            printf("Thank you for visiting the Peaceful Haunted House! Goodbye!\n");
            break;
        }

        room_index = atoi(choice) - 1;

        if (room_index >= 0 && room_index < MAX_ROOMS) {
            exploreRoom(rooms[room_index]);
        } else {
            printf("Invalid room selection. Please try again.\n");
        }
    }

    return 0;
}