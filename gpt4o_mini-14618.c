//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: energetic
#include <stdio.h>
#include <string.h>

// Function to perform a Linear Search
int linearSearch(char treasure[][30], int size, char *target) {
    for (int i = 0; i < size; i++) {
        printf("Searching in box %d: %s...\n", i + 1, treasure[i]);
        if (strcmp(treasure[i], target) == 0) {
            return i; // Found the treasure, return its index
        }
    }
    return -1; // Treasure not found
}

void printTreasureBox(char treasure[][30], int size) {
    printf("Our treasure boxes:\n");
    for (int i = 0; i < size; i++) {
        printf("Box %d: %s\n", i + 1, treasure[i]);
    }
}

int main() {
    // Array of treasure boxes
    char treasure[10][30] = {
        "Gold Coins",
        "Silver Necklace",
        "Emerald Ring",
        "Magic Wand",
        "Ancient Scroll",
        "Dragon Egg",
        "Cursed Amulet",
        "Pirate Map",
        "Hidden Gems",
        "Mystic Crystal"
    };

    int size = sizeof(treasure) / sizeof(treasure[0]);
    printTreasureBox(treasure, size);

    char target[30];
    printf("\nWhat treasure are you looking for? ");
    fgets(target, 30, stdin); // Get the user's input
    target[strcspn(target, "\n")] = 0; // Remove trailing newline character

    printf("\nAlright, let's start our treasure hunt for: '%s'\n", target);

    // Call linear search function
    int resultIndex = linearSearch(treasure, size, target);
    
    // Check the search result
    if (resultIndex != -1) {
        printf("\nHooray! You found the treasure in box %d: %s 🎉\n", resultIndex + 1, treasure[resultIndex]);
    } else {
        printf("\nAlas! The treasure '%s' is not here. Keep searching! 🌊\n", target);
    }

    // Final message to encourage more treasure hunting
    printf("\nRemember, adventurer, treasures can be hidden anywhere!\n");
    printf("Continue the hunt and don't give up! 🚀\n");

    return 0;
}