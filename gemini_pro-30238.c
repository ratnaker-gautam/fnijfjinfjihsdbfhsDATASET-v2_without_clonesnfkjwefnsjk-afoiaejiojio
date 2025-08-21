//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the structure of a diary entry
typedef struct diary_entry {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} diary_entry;

// Define the maximum number of diary entries
#define MAX_ENTRIES 100

// Define the diary array
diary_entry diary[MAX_ENTRIES];

// Define the current number of diary entries
int num_entries = 0;

// Function to add a new diary entry
void add_entry(char *entry) {
    // Check if the diary is full
    if (num_entries == MAX_ENTRIES) {
        printf("Error: Diary is full\n");
        return;
    }

    // Get the current time
    time_t timestamp = time(NULL);

    // Copy the entry into the diary
    strcpy(diary[num_entries].entry, entry);

    // Set the timestamp for the entry
    diary[num_entries].timestamp = timestamp;

    // Increment the number of diary entries
    num_entries++;
}

// Function to print a diary entry
void print_entry(int index) {
    // Check if the index is valid
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid index\n");
        return;
    }

    // Print the entry
    printf("%s\n", diary[index].entry);
}

// Function to print all diary entries
void print_all_entries() {
    // Loop through the diary entries
    for (int i = 0; i < num_entries; i++) {
        // Print the entry
        print_entry(i);
    }
}

// Function to search for a diary entry
int search_entry(char *query) {
    // Loop through the diary entries
    for (int i = 0; i < num_entries; i++) {
        // Check if the entry contains the query
        if (strstr(diary[i].entry, query) != NULL) {
            // Return the index of the entry
            return i;
        }
    }

    // Return -1 if the entry was not found
    return -1;
}

// Function to delete a diary entry
void delete_entry(int index) {
    // Check if the index is valid
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid index\n");
        return;
    }

    // Shift the diary entries down to fill the gap
    for (int i = index; i < num_entries - 1; i++) {
        diary[i] = diary[i + 1];
    }

    // Decrement the number of diary entries
    num_entries--;
}

// Main function
int main() {
    // Add some sample diary entries
    add_entry("Dear Diary,\n\nToday was a great day! I went to the park with my friends and we had a lot of fun. We played on the swings and the slides, and we even had a picnic lunch. I'm so glad I have such great friends.\n\nLove,\n\nYour friend");

    add_entry("Dear Diary,\n\nToday was a tough day. I had a fight with my best friend and I'm really upset. I don't know what to do. I hope we can make up soon.\n\nLove,\n\nYour friend");

    add_entry("Dear Diary,\n\nToday was a good day. I got a promotion at work and I'm really excited about it. I'm going to celebrate with my family tonight.\n\nLove,\n\nYour friend");

    // Print all diary entries
    print_all_entries();

    // Search for a diary entry
    int index = search_entry("park");
    if (index != -1) {
        printf("Found entry at index %d\n", index);
    } else {
        printf("Entry not found\n");
    }

    // Delete a diary entry
    delete_entry(0);

    // Print all diary entries again
    print_all_entries();

    return 0;
}