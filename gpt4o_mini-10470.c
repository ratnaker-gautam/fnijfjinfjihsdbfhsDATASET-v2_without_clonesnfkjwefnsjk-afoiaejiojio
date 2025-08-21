//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREASURES 5
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int found;
} Treasure;

void print_treasures(Treasure *treasures, int count) {
    printf("\nTreasures Found:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", treasures[i].name, treasures[i].found ? "Found" : "Not Found");
    }
}

void initialize_treasures(Treasure *treasures) {
    strncpy(treasures[0].name, "Golden Goblet", NAME_LENGTH);
    strncpy(treasures[1].name, "Silver Sword", NAME_LENGTH);
    strncpy(treasures[2].name, "Ancient Scroll", NAME_LENGTH);
    strncpy(treasures[3].name, "Crystal Skull", NAME_LENGTH);
    strncpy(treasures[4].name, "Magic Ring", NAME_LENGTH);
    
    for (int i = 0; i < MAX_TREASURES; i++) {
        treasures[i].found = 0; // Mark all treasures as not found
    }
}

void find_treasure(Treasure *treasures, int index) {
    if (index < 0 || index >= MAX_TREASURES) {
        printf("Invalid treasure index!\n");
        return;
    }
    if (treasures[index].found) {
        printf("You've already found the %s!\n", treasures[index].name);
    } else {
        treasures[index].found = 1;
        printf("Congratulations! You've found the %s!\n", treasures[index].name);
    }
}

int main() {
    printf("Welcome to the Treasure Hunt Game!\n");
    printf("You can find up to %d treasures.\n", MAX_TREASURES);
    
    // Dynamically allocate memory for treasures
    Treasure *treasures = (Treasure *)malloc(MAX_TREASURES * sizeof(Treasure));
    if (treasures == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    initialize_treasures(treasures);

    int choice;
    while (1) {
        printf("\nChoose a treasure to find (0-%d) or -1 to exit: ", MAX_TREASURES - 1);
        scanf("%d", &choice);
        if (choice == -1) {
            break;
        }
        find_treasure(treasures, choice);
        print_treasures(treasures, MAX_TREASURES);
    }

    // Free allocated memory
    free(treasures);
    printf("Thank you for playing! See you next time!\n");
    
    return 0;
}