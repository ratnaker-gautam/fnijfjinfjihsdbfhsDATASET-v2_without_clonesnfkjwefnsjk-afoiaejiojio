//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RANDOM_ROOM 1
#define HAUNTED_ROOM 2
#define ESCAPE_ROOM 3
#define NUM_ROOMS 10

typedef struct {
    int roomType;
    char description[100];
} Room;

Room rooms[NUM_ROOMS] = {
    {RANDOM_ROOM, "You find yourself in a dark and eerie hallway."},
    {RANDOM_ROOM, "The air is thick with an ominous silence."},
    {RANDOM_ROOM, "You hear the distant sound of creaking floorboards."},
    {HAUNTED_ROOM, "A ghostly figure appears before you!"},
    {RANDOM_ROOM, "You feel a cold breeze brush past your face."},
    {RANDOM_ROOM, "The walls are adorned with eerie portraits."},
    {HAUNTED_ROOM, "A chilling laugh echoes through the room!"},
    {RANDOM_ROOM, "A door slams shut behind you, trapping you inside."},
    {ESCAPE_ROOM, "You see a glimmer of light in the distance - freedom!"},
    {HAUNTED_ROOM, "A spectral hand reaches out to grab you!"}
};

int main() {
    srand(time(NULL));
    int currentRoom = 0;
    int numPlayers = 2; // Romeo and Juliet
    char playerNames[2][20] = {"Romeo", "Juliet"};

    while (currentRoom < NUM_ROOMS) {
        printf("\n%s and %s find themselves in room %d:\n%s",
               playerNames[0], playerNames[1], currentRoom + 1, rooms[currentRoom].description);

        if (rooms[currentRoom].roomType == HAUNTED_ROOM) {
            printf("\nA ghostly figure appears before them!");
        } else if (rooms[currentRoom].roomType == ESCAPE_ROOM) {
            printf("\nThey see a glimmer of light in the distance - freedom!");
        }

        currentRoom++;
        if (currentRoom == NUM_ROOMS) {
            printf("\n%s and %s have escaped the haunted house!", playerNames[0], playerNames[1]);
            break;
        }
    }

    return 0;
}