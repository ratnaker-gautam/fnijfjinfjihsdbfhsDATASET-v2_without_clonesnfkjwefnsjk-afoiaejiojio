//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for each character
typedef struct {
    char name[50];
    int age;
    char role[50];
} Character;

// Define the structure for the play
typedef struct {
    int num_characters;
    Character characters[100];
} Play;

// Function to add a character to the play
void add_character(Play *play, char *name, int age, char *role) {
    int i;
    for (i = 0; i < play->num_characters; i++) {
        if (strcmp(play->characters[i].name, name) == 0) {
            printf("Error: Character %s already exists!\n", name);
            return;
        }
    }
    strcpy(play->characters[play->num_characters].name, name);
    play->characters[play->num_characters].age = age;
    strcpy(play->characters[play->num_characters].role, role);
    play->num_characters++;
}

// Function to search for a character in the play
int search_character(Play *play, char *name) {
    int i;
    for (i = 0; i < play->num_characters; i++) {
        if (strcmp(play->characters[i].name, name) == 0) {
            return i;
        }
    }
    printf("Error: Character %s not found!\n", name);
    return -1;
}

// Function to print the details of a character
void print_character(Play *play, int index) {
    printf("Name: %s\n", play->characters[index].name);
    printf("Age: %d\n", play->characters[index].age);
    printf("Role: %s\n", play->characters[index].role);
}

// Function to print the entire cast of the play
void print_cast(Play *play) {
    int i;
    for (i = 0; i < play->num_characters; i++) {
        print_character(play, i);
    }
}

// Main function to simulate a database query
int main() {
    Play play;
    play.num_characters = 0;

    // Add characters to the play
    add_character(&play, "Romeo", 25, "Lead Actor");
    add_character(&play, "Juliet", 20, "Lead Actress");
    add_character(&play, "Mercutio", 30, "Supporting Actor");
    add_character(&play, "Tybalt", 28, "Supporting Actor");

    // Print the entire cast of the play
    printf("Cast of Romeo and Juliet:\n");
    print_cast(&play);

    // Search for a specific character
    int index = search_character(&play, "Juliet");
    if (index!= -1) {
        printf("\nDetails of Juliet:\n");
        print_character(&play, index);
    }

    return 0;
}