//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ROOMS 5

typedef enum {
    LIVING_ROOM,
    KITCHEN,
    HALLWAY,
    BEDROOM,
    ATTIC,
    EXIT
} RoomType;

typedef struct {
    RoomType type;
    char* description;
    char* ghost_message;
} Room;

Room create_room(RoomType type) {
    Room room;
    room.type = type;

    switch(type) {
        case LIVING_ROOM:
            room.description = "You stand in a dimly lit living room, shadows dance on the walls.";
            room.ghost_message = "A flickering apparition whispers your name...";
            break;
        case KITCHEN:
            room.description = "The kitchen smells of decay, the table is set for a feast of memories.";
            room.ghost_message = "The pots rattle as if being stirred by invisible hands.";
            break;
        case HALLWAY:
            room.description = "A long, narrow hallway stretches into darkness, echoes of laughter fade.";
            room.ghost_message = "Footsteps behind you turn into whispers of forgotten tales.";
            break;
        case BEDROOM:
            room.description = "The bedroom air is stagnant, the bed almost inviting you to lie down forever.";
            room.ghost_message = "A sorrowful voice calls out, begging for release.";
            break;
        case ATTIC:
            room.description = "Dust motes float like lost souls in the eerie light of the attic.";
            room.ghost_message = "A chilling breeze whispers of secrets best left untold.";
            break;
        default:
            room.description = "";
            room.ghost_message = "";
            break;
    }
    return room;
}

void enter_room(Room room) {
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("You have entered the room.\n");
    printf("%s\n", room.description);
    sleep(2);
    printf("Suddenly...\n");
    sleep(1);
    printf("%s\n", room.ghost_message);
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n\n");
}

void navigate_rooms(Room rooms[]) {
    int current_room = 0;
    char input;

    while (1) {
        enter_room(rooms[current_room]);
        printf("What will you do? (n: next, p: previous, x: exit)\n");
        input = getchar();
        while (getchar() != '\n'); // clear buffer

        if (input == 'n') {
            if (current_room < ROOMS - 1) {
                current_room++;
            } else {
                printf("You can't go further. The walls close in...\n\n");
            }
        } else if (input == 'p') {
            if (current_room > 0) {
                current_room--;
            } else {
                printf("The past is not meant to revisit...\n\n");
            }
        } else if (input == 'x') {
            printf("You have chosen to escape the house...\n");
            break;
        } else {
            printf("The house laughs at your indecision.\n\n");
        }
    }
}

int main() {
    Room rooms[ROOMS];

    rooms[LIVING_ROOM] = create_room(LIVING_ROOM);
    rooms[KITCHEN] = create_room(KITCHEN);
    rooms[HALLWAY] = create_room(HALLWAY);
    rooms[BEDROOM] = create_room(BEDROOM);
    rooms[ATTIC] = create_room(ATTIC);

    printf("Welcome to the Haunted House Simulator...\n");
    sleep(1);
    printf("Are you ready to confront your fears?\n");
    sleep(1);
    printf("Here, the past and present mingle like smoke in the air.\n\n");
    sleep(2);

    navigate_rooms(rooms);
    
    printf("As you step out into the dawn, the house fades away...\n");
    printf("Until next time...\n");
    return 0;
}