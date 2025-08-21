//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARACTERS 50
#define MAX_QUESTS 10

typedef struct {
    char name[MAX_CHARACTERS];
    int health;
    int strength;
    int wisdom;
} Character;

typedef struct {
    char title[MAX_CHARACTERS];
    char description[MAX_CHARACTERS];
    int difficulty;
} Quest;

void createCharacter(Character *hero) {
    printf("Pray tell, brave traveler, what name do you wish to bestow upon thy character? ");
    fgets(hero->name, MAX_CHARACTERS, stdin);
    hero->name[strcspn(hero->name, "\n")] = 0; // Remove newline character
    
    hero->health = 100;
    hero->strength = 10;
    hero->wisdom = 5;
    
    printf("Welcome, %s! Thy journey begins.\n", hero->name);
    printf("Health: %d, Strength: %d, Wisdom: %d\n", hero->health, hero->strength, hero->wisdom);
}

void createQuest(Quest *quest, const char *title, const char *description, int difficulty) {
    strncpy(quest->title, title, MAX_CHARACTERS);
    strncpy(quest->description, description, MAX_CHARACTERS);
    quest->difficulty = difficulty;
}

void displayQuest(const Quest *quest) {
    printf("\nQuest Title: %s\n", quest->title);
    printf("Description: %s\n", quest->description);
    printf("Difficulty level: %d\n", quest->difficulty);
}

void startQuest(Character *hero, const Quest *quest) {
    printf("\nThou hast chosen the quest: %s.\n", quest->title);
    if (hero->strength >= quest->difficulty) {
        printf("Thou art strong enough for this venture!\n");
        printf("Thou dost embark upon the quest with fervor!\n");
        hero->health -= quest->difficulty * 2; // Health reduction based on quest difficulty
        printf("After the quest, thy remaining health is: %d\n", hero->health);
    } else {
        printf("Alas! Thou art not strong enough to take on this quest!\n");
        printf("Return when thy strength hath increased!\n");
    }
}

void displayCharacterStatus(const Character *hero) {
    printf("\nCharacter Status of %s:\n", hero->name);
    printf("Health: %d\n", hero->health);
    printf("Strength: %d\n", hero->strength);
    printf("Wisdom: %d\n", hero->wisdom);
}

int main() {
    Character hero;
    Quest quests[MAX_QUESTS];
    int numQuests = 0;
    
    printf("Welcome to the medieval questing grounds!\n");
    createCharacter(&hero);
    
    // Create some quests
    createQuest(&quests[numQuests++], "The Lost Amulet", "Retrieve the amulet from the haunted forest.", 8);
    createQuest(&quests[numQuests++], "Dragon's Lair", "Slay the dragon that terrorizes the village.", 12);
    createQuest(&quests[numQuests++], "Rescue the Prince", "Bring back the captured prince from the sorcerer's tower.", 10);
    
    // Show all available quests
    for (int i = 0; i < numQuests; i++) {
        displayQuest(&quests[i]);
    }

    // Choose a quest to embark on
    int questChoice;
    printf("Choose thy quest by entering the quest number (0 to %d): ", numQuests - 1);
    scanf("%d", &questChoice);
    getchar(); // Clear the newline character after scanf

    if (questChoice >= 0 && questChoice < numQuests) {
        startQuest(&hero, &quests[questChoice]);
    } else {
        printf("Yonder quest number is invalid. Return when thou art ready.\n");
    }

    displayCharacterStatus(&hero);

    printf("Thy journey does not end here. May fortune favor thee, noble hero!\n");
    return 0;
}