//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PATH_LENGTH 10
#define MAX_TREASURES 5

typedef struct {
    char name[30];
    int scaredLevel;
} Player;

typedef struct {
    char description[100];
    int dangerLevel;
} Room;

typedef struct {
    char name[30];
    int value;
    int found;
} Treasure;

Room rooms[] = {
    {"The Dark Hallway", 3},
    {"The Creepy Kitchen", 5},
    {"The Haunted Library", 4},
    {"The Spooky Attic", 6},
    {"The Abandoned Basement", 7}
};

Treasure treasures[MAX_TREASURES] = {
    {"Ancient Pendant", 1000, 0},
    {"Ghostly Mirror", 1500, 0},
    {"Mysterious Key", 500, 0},
    {"Cursed Book", 700, 0},
    {"Old Photograph", 300, 0}
};

int numRooms = sizeof(rooms) / sizeof(Room);

void printTitle() {
    printf("\n*********************************\n");
    printf(" Welcome to the Haunted House!\n");
    printf("*********************************\n");
}

void initializePlayer(Player *player) {
    printf("Enter your character's name: ");
    fgets(player->name, sizeof(player->name), stdin);
    player->name[strcspn(player->name, "\n")] = 0; // Remove newline
    player->scaredLevel = 0;
}

void printRoomDescription(int roomIndex) {
    printf("\nYou are in %s.\n", rooms[roomIndex].description);
    printf("Danger Level: %d\n", rooms[roomIndex].dangerLevel);
}

void randomizeTreasure() {
    srand(time(NULL));
    for (int i = 0; i < MAX_TREASURES; i++) {
        int randomIndex = rand() % numRooms;
        if (!treasures[i].found) {
            treasures[i].found = 1;
            printf("You found a treasure: %s worth %d gold!\n", treasures[i].name, treasures[i].value);
        }
    }
}

void movePlayer(Player *player, int *currentRoomIndex) {
    char response[10];
    int moveSuccess = rand() % 2; // Randomly determine if the move is a success

    printf("You have two options: go deeper into the house (yes/no)? ");
    fgets(response, sizeof(response), stdin);
    response[strcspn(response, "\n")] = 0; // Remove newline

    if (strcmp(response, "yes") == 0) {
        if (moveSuccess) {
            *currentRoomIndex = (*currentRoomIndex + 1) % numRooms;
            printf("\nYou bravely moved to the next room.\n");
        } else {
            player->scaredLevel += rooms[*currentRoomIndex].dangerLevel;
            printf("\nYou felt a chill and got scared!\n");
        }
    } else {
        printf("You chose not to move. Stay cautious!\n");
    }
}

void checkTreasure(Player *player, int roomIndex) {
    if (treasures[rand() % MAX_TREASURES].found) {
        printf("You've already found this treasure!\n");
    } else {
        randomizeTreasure();
    }
}

void displayStatus(Player *player) {
    printf("\n--- Player Status ---\n");
    printf("Name: %s\n", player->name);
    printf("Scared Level: %d\n", player->scaredLevel);
    printf("---------------------\n");
}

int main() {
    Player player;
    int currentRoomIndex = 0, escapeAttempts = 3;

    printTitle();
    initializePlayer(&player);

    while (escapeAttempts > 0 && player.scaredLevel < 20) {
        printRoomDescription(currentRoomIndex);
        displayStatus(&player);

        checkTreasure(&player, currentRoomIndex);
        movePlayer(&player, &currentRoomIndex);

        // Check for escape
        if (player.scaredLevel < 20 && currentRoomIndex == numRooms - 1) {
            printf("You reached the final room! Try to escape!\n");
            escapeAttempts--;
            if (escapeAttempts > 0) {
                printf("You have %d escape attempts left!\n", escapeAttempts);
            } else {
                printf("You have exhausted all attempts! Game Over.\n");
            }
        } else if (player.scaredLevel >= 20) {
            printf("You got too scared and ran away!\nGame Over.\n");
        }
    }

    printf("Thanks for playing, %s! You survived the Haunted House adventure!\n", player.name);
    return 0;
}