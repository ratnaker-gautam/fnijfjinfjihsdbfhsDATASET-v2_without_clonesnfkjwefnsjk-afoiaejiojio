//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_ROOMS 5

typedef struct {
    char description[MAX_INPUT];
    char *choices[MAX_ROOMS];
    int numChoices;
} Room;

void initRooms(Room *rooms) {
    strcpy(rooms[0].description, "You awake in a dimly lit room. The shadows seem to whisper your name. A door to the north and a window to the east beckons you.");
    rooms[0].choices[0] = "NORTH";
    rooms[0].choices[1] = "EAST";
    rooms[0].numChoices = 2;

    strcpy(rooms[1].description, "You enter a hallway dominated by echoing sounds. The walls are cracked and the air smells stale. There’s a staircase leading up and another door to the south.");
    rooms[1].choices[0] = "UP";
    rooms[1].choices[1] = "SOUTH";
    rooms[1].numChoices = 2;

    strcpy(rooms[2].description, "You step outside. The sun is outside, but you feel a sense of dread. People linger but avoid your gaze. There’s a café to the west and an alleyway to the south.");
    rooms[2].choices[0] = "WEST";
    rooms[2].choices[1] = "SOUTH";
    rooms[2].numChoices = 2;

    strcpy(rooms[3].description, "You climb the staircase to find yourself on a rooftop. The world below feels distant, almost surreal. You can see a door leading inside and a ledge to the east.");
    rooms[3].choices[0] = "DOOR";
    rooms[3].choices[1] = "LEDGE";
    rooms[3].numChoices = 2;

    strcpy(rooms[4].description, "You’ve discovered the hidden room filled with old journals. Some pages have been ripped out, leaving behind cryptic notes about hidden dangers. The only exit is where you came from.");
    rooms[4].choices[0] = "BACK";
    rooms[4].numChoices = 1;
}

void printRoomDescription(Room *room) {
    printf("%s\n", room->description);
    for (int i = 0; i < room->numChoices; i++) {
        printf("You can go: %s\n", room->choices[i]);
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    initRooms(rooms);
    int currentRoom = 0;
    char input[MAX_INPUT];

    printf("Creepy Text Adventure Game\n");
    printf("Where secrets lurk and every choice matters.\n");

    while (1) {
        printRoomDescription(&rooms[currentRoom]);
        
        printf("What will you do? ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove trailing newline
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "NORTH") == 0 && currentRoom == 0) {
            currentRoom = 1;
        } else if (strcmp(input, "EAST") == 0 && currentRoom == 0) {
            currentRoom = 2;
        } else if (strcmp(input, "UP") == 0 && currentRoom == 1) {
            currentRoom = 3;
        } else if (strcmp(input, "SOUTH") == 0 && currentRoom == 1) {
            currentRoom = 0;
        } else if (strcmp(input, "WEST") == 0 && currentRoom == 2) {
            printf("You entered the café, but the barista has your face! - GAME OVER\n");
            break;
        } else if (strcmp(input, "SOUTH") == 0 && currentRoom == 2) {
            currentRoom = 4;
        } else if (strcmp(input, "DOOR") == 0 && currentRoom == 3) {
            printf("You stepped inside, only to find a mirror reflecting a stranger - GAME OVER\n");
            break;
        } else if (strcmp(input, "LEDGE") == 0 && currentRoom == 3) {
            printf("You slipped off the ledge, falling into a void of uncertainty - GAME OVER\n");
            break;
        } else if (strcmp(input, "BACK") == 0 && currentRoom == 4) {
            currentRoom = 2;
        } else {
            printf("I can’t help but feel that decision is not what you should be doing right now...\n");
        }
    }

    return 0;
}