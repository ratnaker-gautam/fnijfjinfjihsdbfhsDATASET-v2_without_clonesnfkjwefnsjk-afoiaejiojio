//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for the mutated survivors
typedef struct {
    char name[50];
    int age;
    int mutationLevel;
} Survivor;

// Function prototypes
void initializeSurvivors(Survivor *survivors, int count);
void printSurvivors(Survivor *survivors, int count);
void sortSurvivors(Survivor *survivors, int count);
void swap(Survivor *a, Survivor *b);
void surviveOrPerish(int days, Survivor *survivors, int count);

int main() {
    int survivorCount = 10;
    Survivor *survivors = (Survivor *)malloc(survivorCount * sizeof(Survivor));

    if (survivors == NULL) {
        fprintf(stderr, "Failed to allocate memory for survivors.\n");
        return 1;
    }

    // Initialize survivors with mutated traits
    initializeSurvivors(survivors, survivorCount);
    printf("Initial State of Survivors:\n");
    printSurvivors(survivors, survivorCount);
    
    // Sort survivors based on mutation level
    sortSurvivors(survivors, survivorCount);
    printf("\nSorted Survivors based on Mutation Level:\n");
    printSurvivors(survivors, survivorCount);

    // Simulate days in the wasteland
    surviveOrPerish(5, survivors, survivorCount);

    free(survivors);
    return 0;
}

void initializeSurvivors(Survivor *survivors, int count) {
    const char *names[] = {
        "Hunter", "Valkyrie", "Wraith", "Golem", "Spectre",
        "Phantom", "Shade", "Reaper", "Savage", "Marauder"
    };
    
    for (int i = 0; i < count; i++) {
        strcpy(survivors[i].name, names[i]);
        survivors[i].age = rand() % 50 + 15;  // Age between 15 to 65
        survivors[i].mutationLevel = rand() % 100; // Mutation Level from 0 to 99
    }
}

void printSurvivors(Survivor *survivors, int count) {
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Age: %d, Mutation Level: %d\n",
               survivors[i].name, survivors[i].age, survivors[i].mutationLevel);
    }
}

void sortSurvivors(Survivor *survivors, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (survivors[j].mutationLevel < survivors[j + 1].mutationLevel) {
                swap(&survivors[j], &survivors[j + 1]);
            }
        }
    }
}

void swap(Survivor *a, Survivor *b) {
    Survivor temp = *a;
    *a = *b;
    *b = temp;
}

void surviveOrPerish(int days, Survivor *survivors, int count) {
    printf("\nDays in the Wasteland:\n");

    for (int day = 1; day <= days; day++) {
        printf("Day %d:\n", day);
        for (int i = 0; i < count; i++) {
            int survivalChance = rand() % 100;
            if (survivalChance > survivors[i].mutationLevel) {
                printf("%s survived!\n", survivors[i].name);
            } else {
                printf("%s perished...\n", survivors[i].name);
                // Shift survivors down the array
                for (int j = i; j < count - 1; j++) {
                    survivors[j] = survivors[j + 1];
                }
                count--;
                i--; // Adjust index due to shift
            }
        }
        if (count == 0) {
            printf("All survivors have perished. End of the line...\n");
            break;
        }
    }
}