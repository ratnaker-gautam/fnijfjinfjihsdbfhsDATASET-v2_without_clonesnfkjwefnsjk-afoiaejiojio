//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_ITEMS 10

typedef struct {
    char *name;
    int health;
    int strength;
} Player;

typedef struct {
    char *description;
    char *item;
} Room;

void initializePlayer(Player *player) {
    player->name = "Hero";
    player->health = 100;
    player->strength = 10;
}

void printWelcome() {
    printf("Welcome to the Mysterious Forest!\n");
    printf("You are a brave adventurer venturing into the unknown.\n");
    printf("Your goal is to find the lost treasure and escape the forest alive.\n\n");
}

void printRoomDescription(Room room) {
    printf("%s\n", room.description);
    if (room.item != NULL) {
        printf("You see a %s here.\n", room.item);
    }
}

void exploreRoom(Player *player, Room room) {
    char input[MAX_INPUT];

    printRoomDescription(room);
    printf("What do you want to do? (explore/take item/exit)\n");
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    if (strcmp(input, "explore") == 0) {
        printf("You cautiously explore the surroundings...\n");
        player->health -= 10; // Each exploration reduces health
        printf("Your health is now: %d\n", player->health);
    } else if (strcmp(input, "take item") == 0 && room.item != NULL) {
        printf("You have taken the %s!\n", room.item);
        room.item = NULL;  // Item can only be taken once
    } else if (strcmp(input, "exit") == 0) {
        printf("You decide to leave the room.\n");
    } else {
        printf("Invalid action!\n");
    }

    if (player->health <= 0) {
        printf("You have succumbed to your injuries... Game Over.\n");
        exit(0);
    }
}

int main() {
    Player player;
    Room rooms[3];
    char input[MAX_INPUT];

    initializePlayer(&player);

    rooms[0].description = "You are at the entrance of the forest. It's dark and eerie.";
    rooms[0].item = "lantern";

    rooms[1].description = "You have entered a clearing with sparkling lights.";
    rooms[1].item = "shiny stone";

    rooms[2].description = "This part of the forest feels haunted. Shadows move eerily.";
    rooms[2].item = "ancient scroll";

    printWelcome();

    int roomIndex = 0;
    while (1) {
        exploreRoom(&player, rooms[roomIndex]);

        printf("Where would you like to go next? (0: Entrance, 1: Clearing, 2: Haunted, q: Quit)\n");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        if (strcmp(input, "0") == 0) {
            roomIndex = 0;
        } else if (strcmp(input, "1") == 0) {
            roomIndex = 1;
        } else if (strcmp(input, "2") == 0) {
            roomIndex = 2;
        } else if (strcmp(input, "q") == 0) {
            printf("Thank you for playing! Your adventure ends here.\n");
            break;
        } else {
            printf("Invalid choice! Please select a valid room number.\n");
        }
    }

    return 0;
}