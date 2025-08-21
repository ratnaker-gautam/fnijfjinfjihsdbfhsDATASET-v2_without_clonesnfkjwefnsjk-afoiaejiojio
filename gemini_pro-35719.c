//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10

struct room {
    char name[20];
    int num_items;
    char items[MAX_ITEMS][20];
};

struct house {
    char name[20];
    int num_rooms;
    struct room rooms[MAX_ROOMS];
};

void print_house(struct house *house) {
    printf("House: %s\n", house->name);
    for (int i = 0; i < house->num_rooms; i++) {
        printf("Room: %s\n", house->rooms[i].name);
        for (int j = 0; j < house->rooms[i].num_items; j++) {
            printf("Item: %s\n", house->rooms[i].items[j]);
        }
    }
}

void add_item(struct house *house, char *room_name, char *item_name) {
    for (int i = 0; i < house->num_rooms; i++) {
        if (strcmp(house->rooms[i].name, room_name) == 0) {
            if (house->rooms[i].num_items < MAX_ITEMS) {
                strcpy(house->rooms[i].items[house->rooms[i].num_items++], item_name);
            } else {
                printf("Error: Room is full.\n");
            }
        }
    }
}

void remove_item(struct house *house, char *room_name, char *item_name) {
    for (int i = 0; i < house->num_rooms; i++) {
        if (strcmp(house->rooms[i].name, room_name) == 0) {
            for (int j = 0; j < house->rooms[i].num_items; j++) {
                if (strcmp(house->rooms[i].items[j], item_name) == 0) {
                    for (int k = j + 1; k < house->rooms[i].num_items; k++) {
                        strcpy(house->rooms[i].items[k - 1], house->rooms[i].items[k]);
                    }
                    house->rooms[i].num_items--;
                }
            }
        }
    }
}

int main() {
    struct house house = {"My House", 3, {
        {"Living Room", 3, {"Sword", "Shield", "Armor"}},
        {"Kitchen", 2, {"Pot", "Pan"}},
        {"Bedroom", 1, {"Bed"}}
    }};

    print_house(&house);

    add_item(&house, "Living Room", "Axe");
    remove_item(&house, "Kitchen", "Pot");

    print_house(&house);

    return 0;
}