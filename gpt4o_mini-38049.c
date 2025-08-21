//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A structure that holds the details of a character
typedef struct Character {
    char name[50];
    char role[50];
    int age;
    char love_interest[50];
} Character;

// Function to create a new character
Character create_character(const char *name, const char *role, int age, const char *love_interest) {
    Character new_character;
    strcpy(new_character.name, name);
    strcpy(new_character.role, role);
    new_character.age = age;
    strcpy(new_character.love_interest, love_interest);
    return new_character;
}

// Function to print character details
void print_character(Character character) {
    printf("Character: %s\n", character.name);
    printf("Role: %s\n", character.role);
    printf("Age: %d\n", character.age);
    printf("Love Interest: %s\n", character.love_interest);
    printf("\n");
}

// Function to search for a character by name
Character* search_character(Character *characters, int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(characters[i].name, name) == 0) {
            return &characters[i];
        }
    }
    return NULL;
}

// Simulate a tragic scene
void tragic_scene(Character romeo, Character juliet) {
    printf("Alas! The stars conspire against true love!\n");
    printf("%s, in despair, cries out: 'Oh, %s! How doth fate betray us!'\n", romeo.name, juliet.name);
    printf("In the shadows, %s whispers: 'Together in death, we shall find peace.'\n", juliet.name);
}

int main() {
    // Create characters
    Character characters[4];
    characters[0] = create_character("Romeo", "Lover", 20, "Juliet");
    characters[1] = create_character("Juliet", "Lover", 18, "Romeo");
    characters[2] = create_character("Mercutio", "Friend", 21, "None");
    characters[3] = create_character("Tybalt", "Rival", 22, "None");

    // Print character details
    printf("Welcome to the realm of Verona, where our tale of woe unfolds!\n\n");
    for (int i = 0; i < 4; i++) {
        print_character(characters[i]);
    }

    // Search for a character
    const char *search_name = "Romeo";
    Character *found_character = search_character(characters, 4, search_name);
    if (found_character) {
        printf("Ah, we have found %s, who is a %s and loves %s.\n\n", 
               found_character->name, found_character->role, found_character->love_interest);
    } else {
        printf("Fair character not found!\n\n");
    }

    // Enact a tragic scene
    tragic_scene(characters[0], characters[1]);

    printf("Thus, the curtain falls as love teeters upon the edge of tragedy.\n");
    return 0;
}