//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_ITEMS 20

typedef struct {
    char name[50];
    int value;
} Item;

typedef struct {
    char description[100];
    int num_items;
    Item items[NUM_ITEMS];
} Room;

void init_items(Item items[]) {
    int i;
    for (i = 0; i < NUM_ITEMS; i++) {
        items[i].value = rand() % 100;
    }
}

void init_rooms(Room rooms[]) {
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        rooms[i].num_items = rand() % 5 + 1;
        init_items(rooms[i].items);
        sprintf(rooms[i].description, "Room %d", i + 1);
    }
}

void print_room(const Room *room) {
    int i;
    printf("You are in Room %s.\n", room->description);
    printf("You see the following items:\n");
    for (i = 0; i < room->num_items; i++) {
        printf("- %s (value: %d)\n", room->items[i].name, room->items[i].value);
    }
}

int main() {
    srand(time(NULL));

    Room rooms[NUM_ROOMS];
    init_rooms(rooms);

    int current_room = 0;

    while (1) {
        print_room(&rooms[current_room]);

        char choice;
        printf("What do you want to do? ");
        scanf(" %c", &choice);

        if (choice == 'n') {
            if (current_room < NUM_ROOMS - 1) {
                current_room++;
            } else {
                printf("You reached the end of the haunted house.\n");
                break;
            }
        } else if (choice == 'b') {
            if (current_room > 0) {
                current_room--;
            } else {
                printf("You cannot go back further.\n");
            }
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}