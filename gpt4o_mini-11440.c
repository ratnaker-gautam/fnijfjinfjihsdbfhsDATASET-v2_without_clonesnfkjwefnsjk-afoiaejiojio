//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ANIMALS 100
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int strength;
} Animal;

void swap(Animal *a, Animal *b) {
    Animal temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Animal animals[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (animals[j].strength > animals[j + 1].strength) {
                swap(&animals[j], &animals[j + 1]);
            }
        }
    }
}

void printAnimals(Animal animals[], int n) {
    printf("The Animal Strength Tournament Results:\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %s with strength of %d\n", i + 1, animals[i].name, animals[i].strength);
    }
}

void initializeAnimals(Animal animals[], int *count) {
    strcpy(animals[*count].name, "Lion");
    animals[*count].strength = 95;
    (*count)++;

    strcpy(animals[*count].name, "Elephant");
    animals[*count].strength = 90;
    (*count)++;

    strcpy(animals[*count].name, "Cheetah");
    animals[*count].strength = 80;
    (*count)++;

    strcpy(animals[*count].name, "Gorilla");
    animals[*count].strength = 85;
    (*count)++;

    strcpy(animals[*count].name, "Tiger");
    animals[*count].strength = 92;
    (*count)++;

    strcpy(animals[*count].name, "Wolf");
    animals[*count].strength = 70;
    (*count)++;

    strcpy(animals[*count].name, "Falcon");
    animals[*count].strength = 60;
    (*count)++;

    strcpy(animals[*count].name, "Shark");
    animals[*count].strength = 100;
    (*count)++;

    strcpy(animals[*count].name, "Crocodile");
    animals[*count].strength = 75;
    (*count)++;

    strcpy(animals[*count].name, "Rhino");
    animals[*count].strength = 88;
    (*count)++;
}

int main() {
    Animal animals[MAX_ANIMALS];
    int animalCount = 0;

    // Initialize the animal warriors
    initializeAnimals(animals, &animalCount);
    
    printf("Welcome to the Animal Strength Tournament!\n");
    printf("We have gathered the fiercest warriors:\n");
    printAnimals(animals, animalCount);

    // Sorting the animals based on strength
    bubbleSort(animals, animalCount);

    // Displaying the sorted results
    printAnimals(animals, animalCount);
    
    printf("And the strongest warrior is... the %s!\n", animals[animalCount - 1].name);
    printf("Let the wild spirit guide you!\n");

    return 0;
}