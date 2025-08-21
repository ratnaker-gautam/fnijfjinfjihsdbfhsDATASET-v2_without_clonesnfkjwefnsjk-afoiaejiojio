//GPT-4o-mini DATASET v1.0 Category: Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_DESC_LENGTH 256

typedef struct {
    char description[MAX_DESC_LENGTH];
    int treasure;
    int danger;
} Room;

void initialize_room(Room *room, const char *desc, int treasure, int danger) {
    strncpy(room->description, desc, MAX_DESC_LENGTH);
    room->treasure = treasure;
    room->danger = danger;
}

void display_room(const Room *room) {
    printf("You enter a room: %s\n", room->description);
    if (room->treasure > 0) {
        printf("You found %d gold!\n", room->treasure);
    }
    if (room->danger > 0) {
        printf("Beware! There is danger lurking!\n");
    }
    printf("-------------------\n");
}

int main() {
    srand(time(NULL));
    
    Room dungeon[MAX_ROOMS];
    int room_count = 0;
    int total_gold = 0;
    int total_danger = 0;
    char command[50];

    // Initialize some rooms
    initialize_room(&dungeon[room_count++], "A dimly lit chamber filled with cobwebs.", rand() % 10, rand() % 5);
    initialize_room(&dungeon[room_count++], "A grand hall with ancient runes on the walls.", rand() % 10, rand() % 5);
    initialize_room(&dungeon[room_count++], "A stone room with a flickering torch.", rand() % 10, rand() % 5);
    initialize_room(&dungeon[room_count++], "A dark corner of the dungeon, eerily silent.", rand() % 10, rand() % 5);
    initialize_room(&dungeon[room_count++], "A flooded chamber where water drips from the ceiling.", rand() % 10, rand() % 5);
    initialize_room(&dungeon[room_count++], "A forgotten study with dusty tomes scattered around.", rand() % 10, rand() % 5);
    initialize_room(&dungeon[room_count++], "An old throne room, adorned with rusty decorations.", rand() % 10, rand() % 5);
    initialize_room(&dungeon[room_count++], "A pit filled with bones; this place feels haunted.", rand() % 10, rand() % 5);
    initialize_room(&dungeon[room_count++], "A treasure chamber stacked with gold and jewels!", rand() % 20 + 10, 0);
    initialize_room(&dungeon[room_count++], "A magic circle glows ominously in the center of this room.", 0, rand() % 10);

    int current_room = 0;
    while (1) {
        display_room(&dungeon[current_room]);
        printf("Total gold collected: %d\n", total_gold);
        printf("Enter 'next' to explore another room, or 'quit' to exit: ");
        scanf("%s", command);

        if (strcmp(command, "next") == 0) {
            if (current_room < room_count - 1) {
                current_room++;
                total_gold += dungeon[current_room].treasure;
                total_danger += dungeon[current_room].danger;
            } else {
                printf("You have explored all the rooms! Game over!\n");
                break;
            }
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing! You collected a total of %d gold and faced %d danger.\n", total_gold, total_danger);
            break;
        } else {
            printf("Unknown command. Please enter 'next' or 'quit'.\n");
        }
    }

    return 0;
}