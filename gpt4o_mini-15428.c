//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TREASURE 100
#define MAX_NAME 50

// Structure to represent a treasure
typedef struct {
    char name[MAX_NAME];
    int value;
    int rarity; // 1 to 10 scale
} Treasure;

// Function to mine for treasures
void mine_treasures(Treasure treasures[], int *count) {
    printf("The wise mage sends you on a quest to mine treasures...\n");
    const char *treasure_names[] = {
        "Golden Chalice", "Silver Sword", "Diamond Crown", 
        "Emerald Necklace", "Ruby Ring", "Ancient Tome", 
        "Mystic Gem", "Cursed Amulet", "Enchanted Shield", 
        "Phoenix Feather"
    };
    int i;
    for (i = 0; i < 10; i++) {
        strcpy(treasures[*count].name, treasure_names[i]);
        treasures[*count].value = rand() % 1000 + 100; // Value between 100 and 1100
        treasures[*count].rarity = rand() % 10 + 1; // Rarity between 1 and 10
        (*count)++;
    }
    printf("You have mined %d treasures from the mystical grounds of Datavania!\n", *count);
}

// Function to display treasures
void display_treasures(Treasure treasures[], int count) {
    printf("\nList of Treasures Found:\n");
    printf("-------------------------------------------------\n");
    printf("| %-20s | Value  | Rarity |\n", "Treasure Name");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-20s | %-6d | %-6d |\n", treasures[i].name, treasures[i].value, treasures[i].rarity);
    }
    printf("-------------------------------------------------\n");
}

// Function to get the most valuable treasure
Treasure get_most_valuable_treasure(Treasure treasures[], int count) {
    Treasure most_valuable = treasures[0];
    for (int i = 1; i < count; i++) {
        if (treasures[i].value > most_valuable.value) {
            most_valuable = treasures[i];
        }
    }
    return most_valuable;
}

// Function to sort treasures by rarity
void sort_treasures_by_rarity(Treasure treasures[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (treasures[j].rarity < treasures[j + 1].rarity) {
                Treasure temp = treasures[j];
                treasures[j] = treasures[j + 1];
                treasures[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Treasure treasures[MAX_TREASURE];
    int treasure_count = 0;

    // The Grand Quest Begins
    printf("Welcome to the grand quest of Datavania!\n");
    printf("You are a brave knight on a quest to mine treasures.\n");

    // Mining treasures
    mine_treasures(treasures, &treasure_count);

    // Display mined treasures
    display_treasures(treasures, treasure_count);
    
    // Find the most valuable treasure
    Treasure most_valuable = get_most_valuable_treasure(treasures, treasure_count);
    printf("The most valuable treasure is: %s with a value of %d and rarity of %d.\n", 
           most_valuable.name, most_valuable.value, most_valuable.rarity);

    // Sort treasures by rarity and display
    sort_treasures_by_rarity(treasures, treasure_count);
    printf("\nTreasures sorted by rarity (from highest to lowest):\n");
    display_treasures(treasures, treasure_count);

    printf("Your quest for treasures is complete!\n");
    return 0;
}