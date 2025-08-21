//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARACTERS 20
#define MAX_RELATIONSHIPS 10

typedef struct Relationship {
    char *character;
    char *relationship;
} Relationship;

typedef struct Character {
    char *name;
    Relationship relationships[MAX_RELATIONSHIPS];
    int relationship_count;
} Character;

Character characters[MAX_CHARACTERS];
int character_count = 0;

void add_character(const char *name) {
    if (character_count < MAX_CHARACTERS) {
        characters[character_count].name = strdup(name);
        characters[character_count].relationship_count = 0;
        character_count++;
    } else {
        printf("Cannot add more characters!\n");
    }
}

void add_relationship(const char *char_name, const char *rel_char_name, const char *relationship) {
    for (int i = 0; i < character_count; i++) {
        if (strcmp(characters[i].name, char_name) == 0) {
            Relationship *rel = &characters[i].relationships[characters[i].relationship_count];
            rel->character = strdup(rel_char_name);
            rel->relationship = strdup(relationship);
            characters[i].relationship_count++;
            break;
        }
    }
}

void print_scene() {
    printf("A Scene from Romeo and Juliet:\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < character_count; i++) {
        printf("%s:\n", characters[i].name);
        for (int j = 0; j < characters[i].relationship_count; j++) {
            printf("  %s: %s\n", characters[i].relationships[j].character, characters[i].relationships[j].relationship);
        }
        printf("\n");
    }
    printf("-----------------------------------------\n");
}

void free_memory() {
    for (int i = 0; i < character_count; i++) {
        free(characters[i].name);
        for (int j = 0; j < characters[i].relationship_count; j++) {
            free(characters[i].relationships[j].character);
            free(characters[i].relationships[j].relationship);
        }
    }
}

int main() {
    // Setting the stage for the tragic romance
    add_character("Romeo");
    add_character("Juliet");
    add_character("Mercutio");
    add_character("Tybalt");
    add_character("Benvolio");
    add_character("Capulet");
    add_character("Montague");

    // Relationships
    add_relationship("Romeo", "Juliet", "Lover");
    add_relationship("Romeo", "Mercutio", "Friend");
    add_relationship("Mercutio", "Tybalt", "Rival");
    add_relationship("Juliet", "Tybalt", "Cousin");
    add_relationship("Benvolio", "Tybalt", "Enemy");
    add_relationship("Capulet", "Juliet", "Protective Father");
    add_relationship("Montague", "Romeo", "Concerned Father");

    // Display the dramatic relationships
    print_scene();

    // Free allocated memory
    free_memory();

    return 0;
}