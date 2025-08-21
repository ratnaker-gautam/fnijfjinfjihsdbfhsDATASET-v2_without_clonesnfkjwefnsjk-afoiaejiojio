//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRAITS 5
#define MAX_THEORIES 10
#define BUFFER_SIZE 256

// Declare a structure for characters
typedef struct {
    char name[50];
    char title[50];
    char traits[MAX_TRAITS][50];
} Character;

// Declare a structure for conspiracy theories
typedef struct {
    char theory[BUFFER_SIZE];
} ConspiracyTheory;

// Function prototypes
void generateCharacter(Character *character);
void generateConspiracyTheory(ConspiracyTheory *theory);
void printCharacter(Character character);
void printTheory(ConspiracyTheory theory);

int main() {
    srand(time(NULL)); // Seed the random number generator

    Character character;
    ConspiracyTheory theory;

    // Generate a character and a conspiracy theory
    generateCharacter(&character);
    generateConspiracyTheory(&theory);

    // Print the results
    printf("In the kingdom of Lorehaven...\n");
    printCharacter(character);
    printTheory(theory);

    return 0;
}

// Function to generate a random character
void generateCharacter(Character *character) {
    const char *names[] = {
        "Balthazar", "Eldrin", "Morgath", "Isolde", "Thalindra",
        "Glaedrith", "Kiernan", "Lirael", "Caelum", "Dorian"
    };
    const char *titles[] = {
        "The Cunning", "The Wise", "The Dreaded", "The Enchanter",
        "The Blessed", "The Exiled", "The Visionary", "The Scribe",
        "The Just", "The Shadow"
    };
    const char *traits[MAX_TRAITS][MAX_TRAITS] = {
        {"devious", "wise", "brave", "mysterious", "charming"},
        {"treacherous", "honest", "wily", "ingenious", "timid"},
        {"sneaky", "bold", "curious", "diligent", "impulsive"},
        {"sly", "noble", "cunning", "clever", "fierce"},
        {"wretched", "visionary", "scholarly", "fearsome", "spirited"}
    };

    // Choose random name, title, and traits
    strcpy(character->name, names[rand() % 10]);
    strcpy(character->title, titles[rand() % 10]);
    for (int i = 0; i < MAX_TRAITS; i++) {
        strcpy(character->traits[i], traits[rand() % MAX_TRAITS][rand() % MAX_TRAITS]);
    }
}

// Function to generate a random conspiracy theory
void generateConspiracyTheory(ConspiracyTheory *theory) {
    const char *theories[MAX_THEORIES] = {
        "The King's crown contains mystical stones that control the weather.",
        "Merchants are secretly a guild of sorcerers trading in enchanted goods.",
        "The castle's moat is home to creatures that feed on secrets.",
        "A dragon protects a hidden treasure in the Forest of Whispers.",
        "The Queen has been replaced by a changeling from the Grove of Shadows.",
        "Knights are given potions to enhance their courage during battle.",
        "The court jester knows the secrets of the realm, but speaks only in riddles.",
        "The high priestess communicates directly with a god only she can see.",
        "Every moonless night, the castle gates lock at midnight of their own accord.",
        "A secret society of blacksmiths controls the supply of enchanted weapons."
    };

    strcpy(theory->theory, theories[rand() % MAX_THEORIES]);
}

// Function to print character details
void printCharacter(Character character) {
    printf("Character:\n");
    printf("Name: %s, Title: %s\n", character.name, character.title);
    printf("Traits:\n");
    for (int i = 0; i < MAX_TRAITS; i++) {
        printf(" - %s\n", character.traits[i]);
    }
}

// Function to print the generated conspiracy theory
void printTheory(ConspiracyTheory theory) {
    printf("Conspiracy Theory:\n");
    printf(" - %s\n", theory.theory);
}