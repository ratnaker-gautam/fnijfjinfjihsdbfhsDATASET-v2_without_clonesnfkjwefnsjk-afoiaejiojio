//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Function to create a "Memory Monster" by allocating a dynamic array
int* summon_memory_monster(int size) {
    int* monster = (int*)malloc(size * sizeof(int));
    if (monster == NULL) {
        fprintf(stderr, "The Memory Monster could not be summoned. Exiting...\n");
        exit(EXIT_FAILURE);
    }
    return monster;
}

// Function to feed the Memory Monster
void feed_memory_monster(int* monster, int size) {
    for (int i = 0; i < size; i++) {
        monster[i] = rand() % 100;  // Fill monster with random "food"
    }
}

// Function to grow the Memory Monster
int* grow_memory_monster(int* monster, int old_size, int new_size) {
    int* new_monster = (int*)realloc(monster, new_size * sizeof(int));
    if (new_monster == NULL) {
        fprintf(stderr, "The Memory Monster couldn't grow any larger. Exiting...\n");
        free(monster);
        exit(EXIT_FAILURE);
    }
    return new_monster;
}

// Function to release the Memory Monster back to the wild
void release_memory_monster(int* monster) {
    free(monster);
    printf("The Memory Monster has been released back to the wild.\n");
}

// Function to display the Memory Monster's contents
void display_memory_monster(int* monster, int size) {
    printf("Memory Monster's feast includes:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", monster[i]);
    }
    printf("\n");
}

// Main function where the Monster's story begins
int main() {
    srand(time(NULL));  // Seed random number generator
    int initial_size = 5;  // Starting size of the Memory Monster
    int* memory_monster = summon_memory_monster(initial_size);
    
    // Feed the Memory Monster its initial meal
    feed_memory_monster(memory_monster, initial_size);
    display_memory_monster(memory_monster, initial_size);
    
    // Time to make the Memory Monster grow!
    int new_size = 10;
    printf("\nThe Memory Monster is hungry! It will grow from %d to %d...\n", initial_size, new_size);
    memory_monster = grow_memory_monster(memory_monster, initial_size, new_size);
    feed_memory_monster(memory_monster + initial_size, new_size - initial_size); // Feed the new size
    initial_size = new_size;  // Update the size
    
    // Display the Memory Monster's full belly
    display_memory_monster(memory_monster, initial_size);
    
    // Release the Memory Monster before exiting
    release_memory_monster(memory_monster);
    
    return 0;
}