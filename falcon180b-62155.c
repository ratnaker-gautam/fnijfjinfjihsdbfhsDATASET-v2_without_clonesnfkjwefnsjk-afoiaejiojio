//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of characters for each name
#define MAX_NAME_SIZE 20

// Define the structure for a character in the play
typedef struct {
    char name[MAX_NAME_SIZE];
    int age;
    char role[MAX_NAME_SIZE];
} Character;

// Define the structure for a scene in the play
typedef struct {
    int num_characters;
    Character characters[10];
} Scene;

// Define the structure for the entire play
typedef struct {
    int num_scenes;
    Scene scenes[10];
} Play;

// Function to print the details of a character
void print_character(Character* c) {
    printf("Name: %s\n", c->name);
    printf("Age: %d\n", c->age);
    printf("Role: %s\n", c->role);
}

// Function to print the details of a scene
void print_scene(Scene* s) {
    printf("Number of characters: %d\n", s->num_characters);
    for (int i = 0; i < s->num_characters; i++) {
        print_character(&s->characters[i]);
    }
}

// Function to print the details of the entire play
void print_play(Play* p) {
    printf("Number of scenes: %d\n", p->num_scenes);
    for (int i = 0; i < p->num_scenes; i++) {
        print_scene(&p->scenes[i]);
    }
}

// Main function to initialize the play data and print it
int main() {
    // Initialize the characters for the first scene
    Character romeo = {"Romeo", 25, "Protagonist"};
    Character juliet = {"Juliet", 18, "Protagonist"};
    Character nurse = {"Nurse", 50, "Supporting"};

    // Initialize the first scene
    Scene scene1 = {3, {romeo, juliet, nurse}};

    // Initialize the play data
    Play play = {1, {scene1}};

    // Print the play data
    print_play(&play);

    return 0;
}