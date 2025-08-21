//Gemma-7B DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Define a warrior struct
typedef struct Warrior {
    char name[50];
    int strength;
    int agility;
    int courage;
} Warrior;

// Compare warriors by strength
int compareWarriorsByStrength(Warrior *a, Warrior *b) {
    return b->strength - a->strength;
}

// Compare warriors by agility
int compareWarriorsByAgility(Warrior *a, Warrior *b) {
    return b->agility - a->agility;
}

// Compare warriors by courage
int compareWarriorsByCourage(Warrior *a, Warrior *b) {
    return b->courage - a->courage;
}

int main() {
    // Create an array of warriors
    Warrior warriors[] = {
        {"Bob", 10, 8, 9},
        {"Alice", 8, 10, 7},
        {"Charlie", 9, 7, 8},
        {"Dave", 7, 9, 6},
        {"Eve", 6, 8, 7}
    };

    // Sort the warriors by strength
    qsort(warriors, 5, sizeof(Warrior), compareWarriorsByStrength);

    // Sort the warriors by agility
    qsort(warriors, 5, sizeof(Warrior), compareWarriorsByAgility);

    // Sort the warriors by courage
    qsort(warriors, 5, sizeof(Warrior), compareWarriorsByCourage);

    // Print the sorted warriors
    for (int i = 0; i < 5; i++) {
        printf("%s: Strength - %d, Agility - %d, Courage - %d\n", warriors[i].name, warriors[i].strength, warriors[i].agility, warriors[i].courage);
    }

    return 0;
}