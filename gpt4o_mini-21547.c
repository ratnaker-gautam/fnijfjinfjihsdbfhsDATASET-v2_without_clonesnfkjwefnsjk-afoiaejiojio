//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A noble structure to hold metadata of a valiant knight
typedef struct {
    char name[50];
    int age;
    char title[50];
    char kingdom[50];
} Knight;

// A venerable function to display the metadata of the knight
void displayKnightInfo(Knight knight) {
    printf("Hear ye, hear ye!\n");
    printf("Behold, the Metadata of a Valorous Knight:\n");
    printf("Name: %s\n", knight.name);
    printf("Age: %d Seasons\n", knight.age);
    printf("Title: %s\n", knight.title);
    printf("Kingdom: %s\n", knight.kingdom);
    printf("------------------------------------------------\n");
}

// A mystical function to originate a noble knight
Knight createKnight(char *name, int age, char *title, char *kingdom) {
    Knight knight;
    strcpy(knight.name, name);
    knight.age = age;
    strcpy(knight.title, title);
    strcpy(knight.kingdom, kingdom);
    return knight;
}

// Function to bestow a glorious quest upon the knight
void bestowQuest(Knight *knight) {
    printf("Brave %s of %s!\n", knight->name, knight->kingdom);
    printf("Thou art summoned to embark upon a quest!\n");
    printf("May thy courage shine bright!\n");
}

// The enchanted main function
int main() {
    printf("Welcome to the Realm of Knights and Metadata!\n");
    printf("Assemble the knights and unveil their mysteries:\n");
    printf("------------------------------------------------\n");

    // Create a battalion of noble knights
    Knight knights[3];
    knights[0] = createKnight("Sir Lancelot", 29, "The Loyal", "Camelot");
    knights[1] = createKnight("Lady Guinevere", 28, "The Fair", "Camelot");
    knights[2] = createKnight("Sir Gawain", 30, "The Brave", "Camelot");

    // Display their noble information
    for (int i = 0; i < 3; i++) {
        displayKnightInfo(knights[i]);
    }

    // Bestow quests upon the valiant knights
    for (int i = 0; i < 3; i++) {
        bestowQuest(&knights[i]);
    }

    // A grand farewell to the realm
    printf("May the spirits of valor guide thy path, brave knights!\n");
    printf("Until we meet again in this joyous realm!\n");

    return 0;
}