//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KNIGHTS 100
#define NAME_LENGTH 50

typedef struct Knight {
    char name[NAME_LENGTH];
    int strength;
    int dexterity;
} Knight;

typedef struct Quest {
    char title[NAME_LENGTH];
    int difficulty;
    Knight knights[MAX_KNIGHTS];
    int knight_count;
} Quest;

void initiate_quest(Quest *quest, const char *title, int difficulty) {
    strncpy(quest->title, title, NAME_LENGTH);
    quest->difficulty = difficulty;
    quest->knight_count = 0;

    printf("A noble quest has been initiated: '%s' with difficulty %d!\n", quest->title, quest->difficulty);
}

void recruit_knight(Quest *quest, const char *name, int strength, int dexterity) {
    if (quest->knight_count < MAX_KNIGHTS) {
        strncpy(quest->knights[quest->knight_count].name, name, NAME_LENGTH);
        quest->knights[quest->knight_count].strength = strength;
        quest->knights[quest->knight_count].dexterity = dexterity;
        quest->knight_count++;
        printf("Brave knight %s has joined the quest!\n", name);
    } else {
        printf("Alas! No more knights can join the valiant quest of %s!\n", quest->title);
    }
}

void display_knights(Quest *quest) {
    printf("Knights gathered for the quest '%s':\n", quest->title);
    for (int i = 0; i < quest->knight_count; i++) {
        printf("Knight %d: %s (Strength: %d, Dexterity: %d)\n", 
                i + 1, 
                quest->knights[i].name, 
                quest->knights[i].strength, 
                quest->knights[i].dexterity);
    }
}

int calculate_total_strength(Quest *quest) {
    int total_strength = 0;
    for (int i = 0; i < quest->knight_count; i++) {
        total_strength += quest->knights[i].strength;
    }
    return total_strength;
}

int determine_quest_outcome(Quest *quest) {
    int total_strength = calculate_total_strength(quest);
    printf("Total strength of knights: %d\n", total_strength);
    
    if (total_strength >= quest->difficulty) {
        printf("Thy quest '%s' is destined for glory!\n", quest->title);
        return 1; // Quest successful
    } else {
        printf("Alas! The quest '%s' has failed...\n", quest->title);
        return 0; // Quest failed
    }
}

void embark_on_quest(Quest *quest) {
    display_knights(quest);
    determine_quest_outcome(quest);
}

int main() {
    Quest nobleQuest;
    initiate_quest(&nobleQuest, "The Dragon's Lair", 50);

    recruit_knight(&nobleQuest, "Sir Lancelot", 30, 20);
    recruit_knight(&nobleQuest, "Lady Guinevere", 25, 30);
    recruit_knight(&nobleQuest, "Sir Gawain", 20, 40);
    
    embark_on_quest(&nobleQuest);

    return 0;
}