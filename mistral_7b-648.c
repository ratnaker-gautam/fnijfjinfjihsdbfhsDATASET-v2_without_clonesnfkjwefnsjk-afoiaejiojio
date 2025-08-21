//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define NUM_ROOMS 5

typedef struct {
    char name[MAX_LEN];
    char description[MAX_LEN];
    char exits[NUM_ROOMS][MAX_LEN];
} Room;

Room rooms[NUM_ROOMS] = {
    {"The Enchanted Forest",
     "You find yourself surrounded by tall trees and colorful flowers. A gentle breeze rustles the leaves.\n",
     {"north", "A path leading deeper into the forest"}},

    {"The Haunted Mansion",
     "The dark, creaky mansion looms before you, its windows shattered and boards covering the doors.\n",
     {"east", "A cobweb-covered path to the garden"}},

    {"The Wise Witch's Hut",
     "The hut is small and made of thatched wood. A thick, black smoke rises from the chimney.\n",
     {"west", "The forest path you came from"}},

    {"The Treasure Room",
     "Gold and precious gems cover the floor. A large, ruby-encrusted chest stands in the center.\n",
     {"north", "The corridor leading back to the main hall"}},

    {"The Main Hall",
     "A grand, spacious room with marble floors and high, vaulted ceilings. A magnificent throne sits at the far end.\n",
     {"south", "The winding staircase leading to the upper floor"}}
};

void print_room_description(int room_number) {
    printf("%s\n", rooms[room_number].description);
}

void print_exits(int room_number) {
    printf("Exits:\n");
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (strcmp(rooms[room_number].exits[i], "") != 0) {
            printf("%s: %s\n", rooms[room_number].exits[i], rooms[i].name);
        }
    }
}

int main() {
    int current_room = 0;
    char command[MAX_LEN];

    while (1) {
        print_room_description(current_room);
        print_exits(current_room);
        printf("> ");
        scanf("%s", command);

        if (strcmp(command, "go") == 0) {
            int direction = -1;
            for (int i = 0; i < NUM_ROOMS; i++) {
                if (strcmp(rooms[current_room].exits[i], command) == 0) {
                    direction = i;
                    break;
                }
            }

            if (direction != -1) {
                current_room = direction;
            } else {
                printf("You can't go that way.\n");
            }
        }
    }

    return 0;
}