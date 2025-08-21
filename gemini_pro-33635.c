//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: modular
#include <stdio.h>
#include <string.h>
#include <time.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the structure of a diary entry
typedef struct diary_entry {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} diary_entry_t;

// Define the structure of the digital diary
typedef struct digital_diary {
    int num_entries;
    diary_entry_t entries[100];
} digital_diary_t;

// Create a new digital diary
digital_diary_t* create_digital_diary() {
    digital_diary_t* diary = malloc(sizeof(digital_diary_t));
    diary->num_entries = 0;
    return diary;
}

// Add a new entry to the digital diary
void add_entry(digital_diary_t* diary, char* entry) {
    // Get the current timestamp
    time_t timestamp = time(NULL);

    // Create a new diary entry
    diary_entry_t new_entry = {
        .timestamp = timestamp,
        .entry = entry
    };

    // Add the new entry to the diary
    diary->entries[diary->num_entries] = new_entry;
    diary->num_entries++;
}

// Print all the entries in the digital diary
void print_entries(digital_diary_t* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        // Get the entry
        diary_entry_t entry = diary->entries[i];

        // Print the entry
        printf("Entry %d:\n", i + 1);
        printf("Timestamp: %s\n", ctime(&entry.timestamp));
        printf("Entry: %s\n", entry.entry);
        printf("\n");
    }
}

// Search the digital diary for a specific entry
int search_entry(digital_diary_t* diary, char* search_term) {
    for (int i = 0; i < diary->num_entries; i++) {
        // Get the entry
        diary_entry_t entry = diary->entries[i];

        // Check if the entry contains the search term
        if (strstr(entry.entry, search_term) != NULL) {
            // Return the index of the entry
            return i;
        }
    }

    // Return -1 if the entry was not found
    return -1;
}

// Delete an entry from the digital diary
void delete_entry(digital_diary_t* diary, int index) {
    // Check if the index is valid
    if (index < 0 || index >= diary->num_entries) {
        printf("Invalid index\n");
        return;
    }

    // Shift the entries after the deleted entry to the left
    for (int i = index; i < diary->num_entries - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }

    // Decrement the number of entries
    diary->num_entries--;
}

// Free the memory allocated for the digital diary
void free_digital_diary(digital_diary_t* diary) {
    free(diary);
}

// Main function
int main() {
    // Create a new digital diary
    digital_diary_t* diary = create_digital_diary();

    // Add some entries to the diary
    add_entry(diary, "Dear diary,\nToday was a great day. I went to the park and played with my friends.");
    add_entry(diary, "Dear diary,\nToday was a bit tough. I had a fight with my best friend.");
    add_entry(diary, "Dear diary,\nToday was amazing. I won a prize in a competition.");

    // Print all the entries in the diary
    print_entries(diary);

    // Search for an entry in the diary
    int index = search_entry(diary, "fight");
    if (index != -1) {
        printf("Found entry at index %d\n", index);
    } else {
        printf("Entry not found\n");
    }

    // Delete an entry from the diary
    delete_entry(diary, 1);

    // Print all the entries in the diary
    print_entries(diary);

    // Free the memory allocated for the digital diary
    free_digital_diary(diary);

    return 0;
}