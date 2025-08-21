//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of mystical creatures
#define NUM_CREATURES 100

// Function to cast an enchantment on numbers
void enchant(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = arr[i] * rand() % 1000; // Multiply by a magical factor
    }
}

// A mind-bending magical sorting function
void magical_sort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int j = i - 1;
        int temp = arr[i];
        
        // Traverse backward and rearrange the mystical numbers
        while (j >= 0 && arr[j] > temp) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = temp; // Enchant the position
    }
}

// Function to summon the mystical creatures
void summon_creatures(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100; // Generating mystical numbers
    }
}

// Function to display the enchanted creatures
void display_creatures(int *arr, int n) {
    printf("Mystical Creatures Sorted Order:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int creatures[NUM_CREATURES];
    srand(time(NULL)); // Seed for randomness (the magic source)

    // Summon the magical creatures
    summon_creatures(creatures, NUM_CREATURES);
    printf("Original Order of Mystical Creatures:\n");
    display_creatures(creatures, NUM_CREATURES);

    // Enchant the mystical numbers
    enchant(creatures, NUM_CREATURES);

    // Perform the magical sort
    magical_sort(creatures, NUM_CREATURES);

    // Display the sorted mystical creatures
    display_creatures(creatures, NUM_CREATURES);

    return 0; // The ritual is complete
}