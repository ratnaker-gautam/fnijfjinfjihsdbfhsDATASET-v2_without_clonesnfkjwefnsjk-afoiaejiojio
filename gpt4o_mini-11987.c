//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defines the maximum size of our search space
#define MAX_SIZE 100

// A funny struct to represent a piece of "searching" data
typedef struct {
    int value;
    char *mood; // It will either be "happy" or "sad" depending on its value
} SearchItem;

// Function to generate random moods
const char* generateMood(int value) {
    return (value % 2 == 0) ? "happy" : "sad";
}

// Generates an array of SearchItems filled with random values and moods
void generateSearchItems(SearchItem items[], int size) {
    for (int i = 0; i < size; i++) {
        items[i].value = rand() % 100;  // Random value between 0-99
        items[i].mood = generateMood(items[i].value); // Generate mood based on value
    }
}

// Function that laughs at you while searching
int funnySearch(SearchItem items[], int size, int target) {
    printf("Searching for %d in the land of cheerful bits...\n", target);
    for (int i = 0; i < size; i++) {
        // Take a moment to judge the happiness of each item
        printf("Item %d: Value: %d, Mood: %s... ", i, items[i].value, items[i].mood);
        
        if (items[i].value == target) {
            printf("Found it! It was hiding with a %s mood!\n", items[i].mood);
            return i; // Return the index if found
        } else {
            printf("Nope, just a jolly little explorer...\n");
        }

        // A funny pause to build anticipation
        for (int j = 0; j < 1e7; j++);
    }
    printf("Target %d is off on a vacation somewhere! Or just plain missing.\n", target);
    return -1; // Target not found
}

// A function to swap two SearchItems (because sometimes they just want to swap moods!)
void swap(SearchItem *a, SearchItem *b) {
    SearchItem temp = *a;
    *a = *b;
    *b = temp;
}

// A sorting function that makes the items dance
void danceSort(SearchItem items[], int size) {
    printf("Let's make these items dance! Time for some funky sorting!\n");
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (items[j].value > items[j + 1].value) {
                printf("Swapping %d with %d...\n", items[j].value, items[j + 1].value);
                swap(&items[j], &items[j + 1]); // Swap items
            }
        }
    }
    printf("The items have danced their way into order!\n");
}

// Main function where the magic happens
int main() {
    srand(time(NULL));

    SearchItem items[MAX_SIZE];
    generateSearchItems(items, MAX_SIZE);

    // Display the items before sorting
    printf("Before dancing:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("Value: %d, Mood: %s\n", items[i].value, items[i].mood);
    }

    danceSort(items, MAX_SIZE); // Sort the items (let them dance around)

    // Display the items after sorting
    printf("After dancing:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("Value: %d, Mood: %s\n", items[i].value, items[i].mood);
    }

    // Now let's search for a random target
    int target = rand() % 100; // Random target value
    int resultIndex = funnySearch(items, MAX_SIZE, target); // Look for it

    if (resultIndex != -1) {
        printf("The search was successful! Found at index %d.\n", resultIndex);
    } else {
        printf("Sadly, we could not find that sneaky %d!\n", target);
    }

    return 0; // Exit gracefully
}