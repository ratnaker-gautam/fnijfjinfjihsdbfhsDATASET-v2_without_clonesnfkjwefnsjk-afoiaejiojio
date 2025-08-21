//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ANIMALS 100
#define NAME_LENGTH 30
#define USELESS_FACT "Did you know, penguins can’t fly, but they can waddle like pros!"

typedef struct Animal {
    char name[NAME_LENGTH];
    char species[NAME_LENGTH];
    struct Animal *next;
} Animal;

Animal *head = NULL;

// Function to create a new Animal
Animal *createAnimal(const char *name, const char *species) {
    Animal *newAnimal = (Animal *) malloc(sizeof(Animal));
    strcpy(newAnimal->name, name);
    strcpy(newAnimal->species, species);
    newAnimal->next = NULL;
    return newAnimal;
}

// Function to add an animal to the zoo (linked list)
void addAnimal(const char *name, const char *species) {
    Animal *newAnimal = createAnimal(name, species);
    if (head == NULL) {
        head = newAnimal;
    } else {
        Animal *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newAnimal;
    }
    printf("Added %s, the %s to the zoo!\n", name, species);
}

// Function to display all animals in the zoo
void displayAnimals() {
    printf("\nWelcome to the zoo! Here's the lineup:\n");
    Animal *temp = head;
    if (!temp) {
        printf("Oh no! The zoo is empty! Does this mean we can have ice-cream parties instead?\n");
        return;
    }

    while (temp != NULL) {
        printf("* %s the %s\n", temp->name, temp->species);
        temp = temp->next;
    }
    printf("Remember: %s\n\n", USELESS_FACT);
}

// Function to search for an animal by name
void findAnimal(const char *name) {
    Animal *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            printf("Found! %s is a lovely %s and is currently at the zoo.\n", temp->name, temp->species);
            return;
        }
        temp = temp->next;
    }
    printf("Alas! We can't find %s. Maybe they went out to grab coffee?\n", name);
}

// Function to free all allocated memory
void freeAnimals() {
    Animal *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    // Array to track different animal types
    const char *animalTypes[MAX_ANIMALS] = {
        "Penguin", "Giraffe", "Elephant", "Lion", "Zebra", "Monkey", 
        "Panda", "Kangaroo", "Dolphin", "Unicorn", "Dragon", "Mermaid"
    };
    
    printf("Welcome to the Funny Animal Zoo!\n");

    // Adding animals to the zoo
    addAnimal("Waddles", animalTypes[0]);
    addAnimal("Stretch", animalTypes[1]);
    addAnimal("Dumbo", animalTypes[2]);
    addAnimal("Simba", animalTypes[3]);
    addAnimal("Zorro", animalTypes[4]);
    addAnimal("Jumpy", animalTypes[5]);
    addAnimal("Fluffy", animalTypes[6]);
    addAnimal("Bouncer", animalTypes[7]);
    addAnimal("Flipper", animalTypes[8]);
    addAnimal("Sparkles", animalTypes[9]);
    
    // Display all animals
    displayAnimals();
    
    // Search for an animal
    printf("Who are we looking for, dear zoo keeper? (e.g., Waddles, Jumpy)\n");
    char nameToFind[NAME_LENGTH];
    fgets(nameToFind, NAME_LENGTH, stdin);
    nameToFind[strcspn(nameToFind, "\n")] = 0; // Remove newline character
    findAnimal(nameToFind);
    
    // Clean up the zoo
    freeAnimals();
    printf("All animals have left the zoo safely, no more animal mischief!\n");
    return 0;
}