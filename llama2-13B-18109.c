//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 20
#define MAX_ISLAND_LENGTH 50

struct island {
    char name[MAX_NAME_LENGTH];
    char description[MAX_ISLAND_LENGTH];
};

struct item {
    char name[MAX_NAME_LENGTH];
    char description[MAX_ISLAND_LENGTH];
};

int main() {
    srand(time(NULL));

    // Initialize the game variables
    int current_island = 0;
    int current_item = 0;

    // Create the islands and items
    struct island islands[5] = {
        {"Island of the Ancients", "A mystical island with ancient ruins and mysterious artifacts."},
        {"Island of the Fey", "A magical island inhabited by fey creatures and enchanted forests."},
        {"Island of the Phoenix", "A volcanic island where the phoenix dwells and flames dance."},
        {"Island of the Sirens", "A haunted island where the sirens sing their enchanting songs."},
        {"Island of the Dragons", "A fiery island where the dragons roam and the skies are ablaze."}
    };

    struct item items[5] = {
        {"Water Bottle", "A refreshing water bottle to quench your thirst."},
        {"Healing Potion", "A magical potion that heals your wounds."},
        {"Compass", "A trusty compass that guides you through the islands."},
        {"Map", "A map of the islands and their secrets."},
        {"Seeds of Life", "A bag of seeds that can be planted to grow rare flowers."}
    };

    // Display the game menu
    printf("Welcome to Island Adventure!\n");
    printf("Please choose a destination or item from the menu:\n");
    printf("1. Island of the Ancients\n");
    printf("2. Island of the Fey\n");
    printf("3. Island of the Phoenix\n");
    printf("4. Island of the Sirens\n");
    printf("5. Island of the Dragons\n");
    printf("6. Items\n");
    printf("7. Quit\n");

    // Loop through the game
    while (1) {
        int choice = getchar() - '1';

        // Handle user input
        if (choice == 1) {
            current_island = 0;
        } else if (choice == 2) {
            current_island = 1;
        } else if (choice == 3) {
            current_island = 2;
        } else if (choice == 4) {
            current_island = 3;
        } else if (choice == 5) {
            current_island = 4;
        } else if (choice == 6) {
            current_item = getchar() - '1';
            display_item(items[current_item]);
        } else if (choice == 7) {
            break;
        }

        // Display the game menu
        printf("Please choose a destination or item from the menu:\n");
        printf("1. Island of the Ancients\n");
        printf("2. Island of the Fey\n");
        printf("3. Island of the Phoenix\n");
        printf("4. Island of the Sirens\n");
        printf("5. Island of the Dragons\n");
        printf("6. Items\n");
        printf("7. Quit\n");
    }

    return 0;
}

// Function to display an item
void display_item(struct item item) {
    printf("%s\n", item.name);
    printf("%s\n", item.description);
}