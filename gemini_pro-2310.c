//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

// Data structures
typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

// Global variables
DiaryEntry entries[MAX_ENTRIES];
int num_entries = 0;

// Functions
void add_entry(const char *entry);
void print_entries();

int main() {
    // Initialize the diary
    num_entries = 0;

    // Add some sample entries
    add_entry("Today, I went to the store and bought some groceries.");
    add_entry("I also worked on my project for school.");
    add_entry("I had a lot of fun today!");

    // Print the entries
    print_entries();

    return 0;
}

void add_entry(const char *entry) {
    // Check if the diary is full
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Diary is full.\n");
        return;
    }

    // Get the current time
    time_t timestamp = time(NULL);

    // Copy the entry into the diary
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    entries[num_entries].timestamp = timestamp;

    // Increment the number of entries
    num_entries++;
}

void print_entries() {
    // Print the header
    printf("Digital Diary\n");
    printf("-------------\n");

    // Print each entry
    for (int i = 0; i < num_entries; i++) {
        // Print the timestamp
        char *timestamp_str = ctime(&entries[i].timestamp);
        printf("%s", timestamp_str);

        // Print the entry
        printf("%s\n", entries[i].entry);

        // Print a newline
        printf("\n");
    }
}