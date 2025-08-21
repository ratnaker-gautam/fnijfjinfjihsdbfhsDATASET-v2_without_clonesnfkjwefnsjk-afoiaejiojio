//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_LENGTH 50

// Function prototypes
void display_items(char items[][ITEM_LENGTH], int count);
int linear_search(char items[][ITEM_LENGTH], int count, const char *target);
void find_item();

int main() {
    printf("Welcome to the Whimsical World of Search!\n");
    find_item();
    return 0;
}

void find_item() {
    char items[MAX_ITEMS][ITEM_LENGTH] = {
        "Banana", "Apple", "Orange", "Mango", "Pineapple",
        "Grapefruit", "Blueberry", "Strawberry", "Kiwi",
        "Raspberry", "Peach", "Plum", "Watermelon", "Papaya",
        "Apricot", "Custard apple", "Jackfruit", "Passionfruit",
        "Durian", "Lychee", "Lime", "Tangerine", "Nectarine",
        "Cherries", "Pomegranate", "Persimmon", "Coconut",
        "Fig", "Date", "Dragonfruit", "Starfruit", "Guava",
        "Cranberry", "Blackberry", "Mulberry", "Elderberry",
        "Clementine", "Soursop", "Huckleberry", "Tamarind",
        "Rambutan", "Longan", "Cherimoya", "Kiwano", "Miracle fruit",
        "Yuzu", "Salak", "Mamey sapote", "Pomelo", "Jabuticaba",
        "Langsat", "Rambutan", "Fuyu persimmon", "Buddha's hand",
        "Borojo", "Bignay", "Lanzones", "Mangosteen", "Corossol",
        "Ackee", "Canistel", "Sapodilla", "Langsat", "Sapote",
        "Chayote", "Jicama", "Oca", "Yacon", "Zucchini"
    };

    int item_count = 70; // Total unique items
    char target[ITEM_LENGTH];

    printf("Here is a list of fruit items we have:\n");
    display_items(items, item_count);

    printf("\nEnter the name of the fruit you are seeking: ");
    fgets(target, ITEM_LENGTH, stdin);
    target[strcspn(target, "\n")] = 0; // Remove newline character

    printf("\nSearching for '%s' in the kingdom of fruits...\n", target);

    int result = linear_search(items, item_count, target);
    if (result != -1) {
        printf("Huzzah! '%s' found in the fruit basket at position %d!\n", target, result);
    } else {
        printf("Alas! '%s' is as rare as a unicorn in this fruit kingdom!\n", target);
    }
}

void display_items(char items[][ITEM_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        printf(" - %s\n", items[i]);
    }
}

int linear_search(char items[][ITEM_LENGTH], int count, const char *target) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i], target) == 0) {
            return i; // Found the item, return its index
        }
    }
    return -1; // Item not found
}