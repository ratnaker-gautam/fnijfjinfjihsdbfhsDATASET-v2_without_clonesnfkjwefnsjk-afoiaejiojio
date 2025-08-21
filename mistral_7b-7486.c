//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: immersive
#include <stdio.h>
#include <math.h>
#include <string.h>

// Structure for character information
typedef struct character {
    char name[30];
    int level;
    float health;
    double mana;
    long experience;
} character;

// Function to display character info
void display_character_info(character* character) {
    printf("Name: %s\n", character->name);
    printf("Level: %d\n", character->level);
    printf("Health: %.2f\n", character->health);
    printf("Mana: %.2lf\n", character->mana);
    printf("Experience: %ld\n\n", character->experience);
}

int main() {
    // Global array of 5 characters
    character characters[5];

    // Initializing characters
    strcpy(characters[0].name, "Gandalf");
    characters[0].level = 90;
    characters[0].health = 250.5;
    characters[0].mana = 150.3;
    characters[0].experience = 98000;

    strcpy(characters[1].name, "Frodo");
    characters[1].level = 30;
    characters[1].health = 50.3;
    characters[1].mana = 10.5;
    characters[1].experience = 5000;

    strcpy(characters[2].name, "Aragorn");
    characters[2].level = 70;
    characters[2].health = 180.7;
    characters[2].mana = 30.0;
    characters[2].experience = 35000;

    strcpy(characters[3].name, "Legolas");
    characters[3].level = 60;
    characters[3].health = 120.6;
    characters[3].mana = 200.1;
    characters[3].experience = 25000;

    strcpy(characters[4].name, "Gimli");
    characters[4].level = 40;
    characters[4].health = 150.9;
    characters[4].mana = 0.0;
    characters[4].experience = 12000;

    // Displaying character info for all characters
    for (int i = 0; i < 5; i++) {
        printf("\nCharacter %d:\n", i + 1);
        display_character_info(&characters[i]);
    }

    return 0;
}