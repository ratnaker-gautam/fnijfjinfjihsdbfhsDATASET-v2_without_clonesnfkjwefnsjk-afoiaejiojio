//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_ITEMS 5

typedef struct {
    char name[30];
    int description[100];
    int num_items;
    int items[NUM_ITEMS];
} Room;

int main() {
    srand(time(NULL));

    Room rooms[NUM_ROOMS];

    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].num_items = rand() % 5 + 1;
        for (int j = 0; j < rooms[i].num_items; j++) {
            rooms[i].items[j] = rand() % 10 + 1;
        }
    }

    int player_room = rand() % NUM_ROOMS;
    printf("You wake up in a dark and eerie room. You can't remember how you got here.\n");
    printf("The only thing you know is that you have to find a way out of this haunted house.\n");
    printf("You are currently in Room %d.\n", player_room + 1);

    int choice;
    while (1) {
        printf("What do you want to do?\n");
        printf("1. Move to another room\n");
        printf("2. Search for items\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int new_room;
            printf("Which room do you want to move to?\n");
            scanf("%d", &new_room);

            if (new_room >= 0 && new_room < NUM_ROOMS) {
                printf("You move to Room %d.\n", new_room + 1);
                player_room = new_room;
            } else {
                printf("Invalid room number.\n");
            }
        } else if (choice == 2) {
            int found_items = 0;
            for (int i = 0; i < rooms[player_room].num_items; i++) {
                int item = rooms[player_room].items[i];
                printf("You find a %s.\n", item == 1? "key" : item == 2? "candle" : item == 3? "book" : item == 4? "painting" : "mirror");
                found_items++;
            }

            if (found_items == 0) {
                printf("You don't find anything.\n");
            }
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}