//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char description[MAX_LENGTH];
    int hasTreasure; // 0 for no, 1 for yes
} Room;

typedef struct {
    int level;
    int health;
} Character;

void introduction() {
    printf("Welcome to the Mysterious Dungeon!\n");
    printf("You are a brave adventurer searching for treasures.\n");
    printf("Navigate through the rooms to find the treasure and escape!\n\n");
}

void displayRoom(Room room) {
    printf("%s\n", room.description);
    if (room.hasTreasure) {
        printf("You see a shiny treasure chest nearby!\n");
    }
}

void getInput(char *input) {
    printf("> ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

void nextRoom(int *currentRoom, Room rooms[], Character *character) {
    if (*currentRoom < 3) {
        (*currentRoom)++;
    }
}

void fightMonster(Character *character) {
    printf("A wild monster appears!\n");
    printf("You fight the monster!\n");
    int damage = rand() % 20;
    printf("You took %d damage!\n", damage);
    character->health -= damage;
    if (character->health <= 0) {
        printf("You have been defeated! Game Over.\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    
    Room rooms[4] = {
        {"You are in a dimly lit cave. There's an exit to the north.", 0},
        {"You enter a room filled with ancient carvings. You hear a growl.", 0},
        {"This room is bright with gold everywhere! There's a treasure chest.", 1},
        {"You've found the exit! You've made it out alive!\n", 0}
    };
    
    Character character = {1, 100};
    int currentRoom = 0;
    char input[MAX_LENGTH];

    introduction();
    
    while (1) {
        displayRoom(rooms[currentRoom]);
        
        if (currentRoom == 2) { // In the treasure room
            printf("Would you like to take the treasure? (yes/no)\n");
            getInput(input);
            if (strcmp(input, "yes") == 0) {
                printf("You have collected the treasure! Now exit the dungeon!\n");
                currentRoom++;
            } else {
                printf("You chose to leave the treasure and move onwards.\n");
                nextRoom(&currentRoom, rooms, &character);
            }
        } else if (currentRoom == 1) { // In the monster room
            printf("Would you like to fight the monster? (yes/no)\n");
            getInput(input);
            if (strcmp(input, "yes") == 0) {
                fightMonster(&character);
                if (character.health > 0) {
                    printf("You defeated the monster!\n");
                    nextRoom(&currentRoom, rooms, &character);
                }
            } else {
                printf("You chose to flee the room!\n");
                nextRoom(&currentRoom, rooms, &character);
            }
        } else {
            printf("Where would you like to go? (north to exit next)\n");
            getInput(input);
            if (strcmp(input, "north") == 0) {
                nextRoom(&currentRoom, rooms, &character);
            } else {
                printf("Invalid direction. Try again.\n");
            }
        }

        if (currentRoom >= 3) {
            printf("Congratulations! You've escaped the dungeon! 🏆\n");
            break;
        }
    }

    return 0;
}