//GEMINI-pro DATASET v1.0 Category: Game ; Style: lively
// A tale of two squirrels, Nutty and Cheeky, embarking on a thrilling acorn expedition.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defining squirrel characteristics: agility, stealth, and stash size
typedef struct {
    int agility;
    int stealth;
    int stashSize;
} Squirrel;

// Initializing Nutty and Cheeky
Squirrel Nutty = {7, 4, 0};
Squirrel Cheeky = {5, 8, 0};

// Creating an enchanted forest with towering trees
char forestGrid[10][10];

// Randomly placing acorns throughout the forest
void populateForest() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (rand() % 10 == 0) {
                forestGrid[i][j] = 'A';
            }
            else {
                forestGrid[i][j] = ' ';
            }
        }
    }
}

// Nutty's stealthy adventure: searching for hidden acorns
void NuttysQuest() {
    int totalAcorns = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (forestGrid[i][j] == 'A' && Nutty.stealth > rand() % 10) {
                totalAcorns++;
                Nutty.stashSize++;
                forestGrid[i][j] = ' ';
            }
        }
    }
    printf("Nutty's stealth paid off! She found %d acorns.\n", totalAcorns);
}

// Cheeky's acrobatic expedition: leaping for the highest acorns
void CheekysQuest() {
    int totalAcorns = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (forestGrid[i][j] == 'A' && Cheeky.agility > rand() % 10) {
                totalAcorns++;
                Cheeky.stashSize++;
                forestGrid[i][j] = ' ';
            }
        }
    }
    printf("Cheeky's agility proved fruitful! She collected %d acorns.\n", totalAcorns);
}

// Displaying the forest and the squirrels' progress
void displayForest() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf(" %c", forestGrid[i][j]);
        }
        printf("\n");
    }
    printf("Nutty's stash: %d acorns\n", Nutty.stashSize);
    printf("Cheeky's stash: %d acorns\n", Cheeky.stashSize);
}

int main() {
    srand(time(NULL));
    populateForest();
    NuttysQuest();
    CheekysQuest();
    displayForest();
    return 0;
}