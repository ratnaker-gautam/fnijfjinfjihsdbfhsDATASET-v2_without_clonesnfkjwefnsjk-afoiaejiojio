//GPT-4o-mini DATASET v1.0 Category: Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define NUM_ROOMS 5
#define TREASURE_ID 1
#define MONSTER_ID 2

typedef struct {
    char name[MAX_SIZE];
    int id;
    char description[MAX_SIZE];
} Room;

typedef struct {
    char name[MAX_SIZE];
    int treasures_collected;
} Player;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance Hall");
    rooms[0].id = 0;
    strcpy(rooms[0].description, "You are at the entrance of the dark and mysterious dungeon.");

    strcpy(rooms[1].name, "Treasure Chamber");
    rooms[1].id = TREASURE_ID;
    strcpy(rooms[1].description, "This room glimmers with the shine of gold. You've found treasure!");

    strcpy(rooms[2].name, "Monster's Lair");
    rooms[2].id = MONSTER_ID;
    strcpy(rooms[2].description, "A ferocious monster lurks here! You must escape!");

    strcpy(rooms[3].name, "Library of the Damned");
    rooms[3].id = 3;
    strcpy(rooms[3].description, "Books float around you. Knowledge here may save you!");

    strcpy(rooms[4].name, "The Exit");
    rooms[4].id = 4;
    strcpy(rooms[4].description, "You've found the exit to freedom!");
}

void printRoomDetails(Room room) {
    printf("\nYou are in: %s\n", room.name);
    printf("%s\n", room.description);
}

int getUserInput(const char *prompt) {
    int choice;
    printf("%s", prompt);
    while (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        printf("Invalid input, please enter a number between 1 and 3: ");
        while(getchar() != '\n'); // clear invalid input from buffer
    }
    return choice;
}

void playGame() {
    Room rooms[NUM_ROOMS];
    Player player = { "Adventurer", 0 };
    int currentRoom = 0;

    initializeRooms(rooms);
    
    while (currentRoom < NUM_ROOMS) {
        printRoomDetails(rooms[currentRoom]);
        
        if (rooms[currentRoom].id == TREASURE_ID) {
            printf("You've collected a treasure! Total treasures: %d\n", ++player.treasures_collected);
            currentRoom++; // Move to next room after collecting
            continue;
        } else if (rooms[currentRoom].id == MONSTER_ID) {
            printf("A monster has attacked you! You have to escape!\n");
            currentRoom--; // Go back to the previous room
            continue;
        }

        printf("\nChoose your action:\n1. Move to the next room\n2. Stay and explore\n3. Exit game\nYour choice: ");
        int action = getUserInput("");

        if (action == 1) {
            currentRoom++;
        } else if (action == 2) {
            printf("You chose to explore this room. No actions taken.\n");
        } else {
            printf("Exiting game. Thanks for playing!\n");
            break;
        }
    }

    if (currentRoom >= NUM_ROOMS) {
        printf("Congratulations %s! You have navigated through the dungeon and collected %d treasures!\n", player.name, player.treasures_collected);
    }
}

int main() {
    printf("Welcome to the Dungeon Adventure Game!\n");
    playGame();
    return 0;
}