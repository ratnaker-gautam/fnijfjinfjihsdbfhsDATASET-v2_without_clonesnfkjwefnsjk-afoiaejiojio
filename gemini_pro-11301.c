//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the structure of a diary entry
typedef struct diary_entry {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} diary_entry_t;

// Define the structure of a digital diary
typedef struct digital_diary {
    char filename[256];
    FILE *file;
    int num_entries;
    diary_entry_t *entries;
} digital_diary_t;

// Function to create a new digital diary
digital_diary_t *create_digital_diary(char *filename) {
    // Allocate memory for the digital diary
    digital_diary_t *diary = malloc(sizeof(digital_diary_t));

    // Set the filename of the digital diary
    strcpy(diary->filename, filename);

    // Open the file for writing
    diary->file = fopen(diary->filename, "w");

    // Set the number of entries to 0
    diary->num_entries = 0;

    // Set the entries to NULL
    diary->entries = NULL;

    // Return the digital diary
    return diary;
}

// Function to add a new entry to a digital diary
void add_entry(digital_diary_t *diary, char *entry) {
    // Allocate memory for the new entry
    diary_entry_t *new_entry = malloc(sizeof(diary_entry_t));

    // Set the timestamp of the new entry
    new_entry->timestamp = time(NULL);

    // Set the entry of the new entry
    strcpy(new_entry->entry, entry);

    // Increase the number of entries
    diary->num_entries++;

    // Reallocate memory for the entries array
    diary->entries = realloc(diary->entries, diary->num_entries * sizeof(diary_entry_t));

    // Add the new entry to the entries array
    diary->entries[diary->num_entries - 1] = *new_entry;

    // Write the new entry to the file
    fprintf(diary->file, "%ld %s\n", new_entry->timestamp, new_entry->entry);
}

// Function to print the entries of a digital diary
void print_entries(digital_diary_t *diary) {
    // Loop through the entries
    for (int i = 0; i < diary->num_entries; i++) {
        // Print the timestamp of the entry
        printf("%ld ", diary->entries[i].timestamp);

        // Print the entry
        printf("%s\n", diary->entries[i].entry);
    }
}

// Function to free the memory allocated for a digital diary
void free_digital_diary(digital_diary_t *diary) {
    // Free the memory allocated for the entries array
    free(diary->entries);

    // Close the file
    fclose(diary->file);

    // Free the memory allocated for the digital diary
    free(diary);
}

// Main function
int main() {
    // Create a new digital diary
    digital_diary_t *diary = create_digital_diary("diary.txt");

    // Add a new entry to the digital diary
    add_entry(diary, "This is my first entry.");

    // Add another entry to the digital diary
    add_entry(diary, "This is my second entry.");

    // Print the entries of the digital diary
    print_entries(diary);

    // Free the memory allocated for the digital diary
    free_digital_diary(diary);

    return 0;
}