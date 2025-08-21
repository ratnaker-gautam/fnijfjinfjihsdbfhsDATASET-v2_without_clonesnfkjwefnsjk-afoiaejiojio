//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define NUM_ROOMS 5

typedef struct Room {
    char description[256];
    struct Room *next_room[3]; // Three possible next rooms
} Room;

void initialize_rooms(Room rooms[]) {
    // Room 1
    strcpy(rooms[0].description, "You are in a mystical forest. A path leads north and a cave lies to the east.");
    rooms[0].next_room[0] = &rooms[1]; // North
    rooms[0].next_room[1] = &rooms[2]; // East
    rooms[0].next_room[2] = NULL; // No south

    // Room 2
    strcpy(rooms[1].description, "You are at the edge of a shimmering lake. A path leads south back to the forest.");
    rooms[1].next_room[0] = &rooms[0]; // South
    rooms[1].next_room[1] = NULL; // No east
    rooms[1].next_room[2] = NULL; // No north

    // Room 3
    strcpy(rooms[2].description, "You are inside a dark cave. It echoes your every move. There is a way back west to the forest.");
    rooms[2].next_room[0] = &rooms[0]; // West
    rooms[2].next_room[1] = NULL; // No north
    rooms[2].next_room[2] = NULL; // No east
}

void print_room_info(Room *current_room) {
    printf("%s\n", current_room->description);
}

int main() {
    Room rooms[NUM_ROOMS];
    initialize_rooms(rooms);
    
    Room *current_room = &rooms[0];
    char command[MAX_INPUT];

    printf("Welcome to the Shape Shifting Adventure Game!\n");
    printf("You can navigate through the world by typing commands. Use 'north', 'south', 'east', or 'west' to move, or 'quit' to exit.\n");

    while (1) {
        print_room_info(current_room);
        
        printf("> ");
        fgets(command, MAX_INPUT, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else if (strcmp(command, "north") == 0 && current_room->next_room[0]) {
            current_room = current_room->next_room[0];
        } else if (strcmp(command, "south") == 0 && current_room->next_room[1]) {
            current_room = current_room->next_room[1];
        } else if (strcmp(command, "east") == 0 && current_room->next_room[2]) {
            current_room = current_room->next_room[2];
        } else if (strcmp(command, "west") == 0 && current_room->next_room[0]) {
            current_room = current_room->next_room[0]; // Treats 'west' as 'north' for this demo
        } else {
            printf("You can't go that way!\n");
        }
        
        // Shape Shift logic
        if (strcmp(current_room->description, "You are inside a dark cave. It echoes your every move. There is a way back west to the forest.") == 0) {
            printf("The cave suddenly begins to shake!\n");
            printf("You feel a surge of energy and transform into a mystical creature!\n");
            printf("You can now move north into the depths of the cave!\n");

            // If the user was in the cave, allow them to move north
            printf("Type 'north' to explore further into the cave or 'south' to retrace your steps back to the forest.\n");

            while (1) {
                printf("> ");
                fgets(command, MAX_INPUT, stdin);
                command[strcspn(command, "\n")] = 0; // Remove newline character

                if (strcmp(command, "south") == 0) {
                    current_room = &rooms[0]; // Goes back to forest
                    break;
                } else if (strcmp(command, "north") == 0) {
                    printf("You venture deeper into the cave and find a hidden treasure!\n");
                    printf("Congratulations! You have found the magical stone of the forest!\n");
                    break;
                } else {
                    printf("You can't go that way!\n");
                }
            }
        }
    }
    
    return 0;
}