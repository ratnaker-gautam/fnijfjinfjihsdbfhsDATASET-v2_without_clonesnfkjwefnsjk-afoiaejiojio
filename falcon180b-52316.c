//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 5
#define MAX_ITEMS 10
#define MAX_ACTIONS 10
#define MAX_ROOM_DESCRIPTIONS 100

typedef struct {
    char *description;
    int items[MAX_ITEMS];
    int num_items;
} Room;

typedef struct {
    char *name;
    int room_index;
} Item;

typedef struct {
    char *description;
    int room_index;
} Action;

int main() {
    srand(time(NULL));

    Room rooms[ROOMS];
    Item items[MAX_ITEMS];
    Action actions[MAX_ACTIONS];

    for (int i = 0; i < ROOMS; i++) {
        rooms[i].num_items = rand() % MAX_ITEMS + 1;
        for (int j = 0; j < rooms[i].num_items; j++) {
            items[j].room_index = i;
        }
    }

    for (int i = 0; i < MAX_ACTIONS; i++) {
        actions[i].room_index = rand() % ROOMS;
    }

    for (int i = 0; i < ROOMS; i++) {
        rooms[i].description = malloc(MAX_ROOM_DESCRIPTIONS * sizeof(char));
        sprintf(rooms[i].description, "You are in room %d. There are %d items here.\n", i + 1, rooms[i].num_items);
        for (int j = 0; j < rooms[i].num_items; j++) {
            items[j].name = malloc(MAX_ROOM_DESCRIPTIONS * sizeof(char));
            sprintf(items[j].name, "Item %d", j + 1);
            strcat(rooms[i].description, items[j].name);
            strcat(rooms[i].description, "\n");
        }
    }

    int player_room = 0;

    while (1) {
        system("clear");
        printf("You are in room %d.\n", player_room + 1);
        for (int i = 0; i < rooms[player_room].num_items; i++) {
            printf("There is an item here: %s\n", items[i].name);
        }

        printf("What do you want to do? ");
        char action[MAX_ROOM_DESCRIPTIONS];
        scanf("%s", action);

        for (int i = 0; i < MAX_ACTIONS; i++) {
            if (strcmp(action, actions[i].description) == 0) {
                player_room = actions[i].room_index;
                break;
            }
        }
    }

    return 0;
}