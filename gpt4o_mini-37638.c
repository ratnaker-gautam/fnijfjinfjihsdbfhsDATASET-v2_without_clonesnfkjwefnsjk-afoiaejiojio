//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SURVIVORS 100
#define SUPPLIES_COUNT 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int food;
    int water;
    int ammunition;
} Survivor;

void initializeSurvivors(Survivor survivors[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(survivors[i].name, NAME_LENGTH, "Survivor%d", i + 1);
        survivors[i].food = rand() % 100;           // Random food units
        survivors[i].water = rand() % 100;          // Random water units
        survivors[i].ammunition = rand() % 50;      // Random ammunition units
    }
}

void displaySurvivors(Survivor survivors[], int count) {
    printf("Survivors Report:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Food: %d, Water: %d, Ammunition: %d\n",
               survivors[i].name, survivors[i].food,
               survivors[i].water, survivors[i].ammunition);
    }
    printf("------------------------------------------------\n");
}

int searchSurvivor(Survivor survivors[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(survivors[i].name, name) == 0) {
            return i; // Return the index of the found survivor
        }
    }
    return -1; // Survivor not found
}

void findSurvivor(Survivor survivors[], int count) {
    char name[NAME_LENGTH];
    printf("Enter the name of the survivor you want to find: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline character

    int index = searchSurvivor(survivors, count, name);
    if (index != -1) {
        printf("Survivor found!\n");
        printf("Name: %s, Food: %d, Water: %d, Ammunition: %d\n",
               survivors[index].name, survivors[index].food,
               survivors[index].water, survivors[index].ammunition);
    } else {
        printf("Survivor '%s' not found in this desolate wasteland.\n", name);
    }
}

int main() {
    srand((unsigned int)time(NULL)); // Seed the random number generator
    Survivor survivors[MAX_SURVIVORS];
    int survivorCount = 10; // Number of survivors to simulate

    initializeSurvivors(survivors, survivorCount);
    displaySurvivors(survivors, survivorCount);

    char command[10];
    
    while (1) {
        printf("Command (find or exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        if (strcmp(command, "find") == 0) {
            findSurvivor(survivors, survivorCount);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the wasteland survivor tracker.\n");
            break;
        } else {
            printf("Unknown command. Try again.\n");
        }
    }

    return 0;
}