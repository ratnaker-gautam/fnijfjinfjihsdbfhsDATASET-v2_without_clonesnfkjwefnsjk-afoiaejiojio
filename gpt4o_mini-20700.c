//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_ROOMS 5
#define MAX_MONSTERS 3

const char *rooms[NUM_ROOMS] = {
    "an eerie hallway",
    "a dark closet",
    "a damp cellar",
    "an abandoned living room",
    "a spooky attic"
};

const char *monsters[MAX_MONSTERS] = {
    "a ghost",
    "a zombie",
    "a witch"
};

void printWelcome() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are about to enter a haunted house filled with terrifying surprises...\n");
    printf("Be careful and try to survive the encounter with monsters!\n");
    printf("\nPress Enter to start your adventure...");
    getchar();
}

void printRandomRoom(int roomIndex) {
    printf("You enter %s...\n", rooms[roomIndex]);
}

int encounterMonster() {
    return rand() % MAX_MONSTERS;
}

void handleMonsterEncounter(int monsterIndex) {
    printf("Oh no! You encountered %s!\n", monsters[monsterIndex]);
    printf("Do you want to (f)ight or (r)un away? ");
    char choice = getchar();
    
    if (choice == 'f') {
        printf("You decided to fight!\n");
        printf("You bravely face %s, but... it's too strong!\n", monsters[monsterIndex]);
        printf("You have been defeated.\n");
        exit(0);
    } else if (choice == 'r') {
        printf("You chose to run away!\n");
        printf("You escape back to the safety of the previous room.\n");
    } else {
        printf("Invalid choice! The monster attacks!\n");
        printf("You have been defeated.\n");
        exit(0);
    }
}

void playGame() {
    srand(time(NULL));
    int currentRoom = 0;
    
    while (currentRoom < NUM_ROOMS) {
        printRandomRoom(currentRoom);
        
        if (rand() % 2 == 0) { // 50% chance of encountering a monster
            int monsterIndex = encounterMonster();
            handleMonsterEncounter(monsterIndex);
        } else {
            printf("The room is empty. You feel a little safer.\n");
        }
        
        printf("\nDo you want to move to the next room? (y/n): ");
        char move = getchar();
        getchar(); // Consume the newline
        
        if (move != 'y') {
            printf("You decided to stay in this room forever...\n");
            break;
        }
        
        currentRoom++;
    }

    if (currentRoom == NUM_ROOMS) {
        printf("Congratulations! You've explored all the rooms in the haunted house!\n");
    } else {
        printf("Thank you for playing!\n");
    }
}

int main() {
    printWelcome();
    playGame();

    return 0;
}