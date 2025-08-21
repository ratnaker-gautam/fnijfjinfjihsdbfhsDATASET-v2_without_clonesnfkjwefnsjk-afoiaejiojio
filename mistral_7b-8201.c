//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROOMS_NUM 5
#define MAX_DESC_LEN 100

typedef struct {
    char name[20];
    char description[MAX_DESC_LEN];
    int is_haunted;
} Room;

Room rooms[ROOMS_NUM];

void initialize_rooms() {
    strcpy(rooms[0].name, "Foyer");
    strcpy(rooms[0].description, "A large, dimly lit room with an antique grandfather clock ticking ominously in the corner.");
    rooms[0].is_haunted = 0;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "A dusty room filled with old books and creaking shelves. The air is thick with the smell of mold.");
    rooms[1].is_haunted = 1;

    strcpy(rooms[2].name, "Dining Room");
    strcpy(rooms[2].description, "A grand room with a long wooden table and ornate chairs. The table is set for a formal dinner, but no one is there.");
    rooms[2].is_haunted = 0;

    strcpy(rooms[3].name, "Ballroom");
    strcpy(rooms[3].description, "A large, open room with chandeliers and mirrored walls. The air is cold and still.");
    rooms[3].is_haunted = 1;

    strcpy(rooms[4].name, "Basement");
    strcpy(rooms[4].description, "A damp, musty room filled with cobwebs and rusted tools. The air is heavy with the smell of decay.");
    rooms[4].is_haunted = 1;
}

void simulate_haunting(Room *room) {
    if (room->is_haunted) {
        printf("\nSudden cold gusts of wind blow through the room.\n");
        printf("A faint, ghostly whisper seems to echo through the room: \"You should not be here...\"\n");
    }
}

void explore_room(int room_num) {
    printf("\nYou enter %s.\n", rooms[room_num].name);
    printf("%s\n\n", rooms[room_num].description);
    simulate_haunting(&rooms[room_num]);
}

int main() {
    srand(time(NULL));

    initialize_rooms();

    int current_room = 0;
    int exploration_time = 10;

    printf("\nWelcome to the Haunted House!\n");

    while (exploration_time > 0) {
        explore_room(current_room);

        if (rooms[current_room].is_haunted && rand() % 5 == 0) {
            printf("You feel a strange urge to leave this room...\n");
            current_room = (current_room + 1) % ROOMS_NUM;
        } else {
            printf("You spend some time exploring the room further.\n");
            exploration_time--;
        }
    }

    printf("You have completed your exploration of the Haunted House.\n");

    return 0;
}