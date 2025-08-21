//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 100
#define ENTRY_MAX_LENGTH 256

// Structure to hold diary entries
typedef struct {
    char date[20];  // Date of entry (YYYY-MM-DD)
    char entry[ENTRY_MAX_LENGTH];  // Entry text
} diary_entry_t;

// Function to read and write diary entries
void read_diary(diary_entry_t *entries, int max_entries) {
    // Open diary file in read/write mode
    FILE *diary_file = fopen("diary.txt", "r+");

    // Read existing entries and store in memory
    for (int i = 0; i < max_entries; i++) {
        fscanf(diary_file, "%19s %255s", entries[i].date, entries[i].entry);
    }

    // Close diary file
    fclose(diary_file);
}

void write_diary(diary_entry_t *entries, int max_entries) {
    // Open diary file in write mode
    FILE *diary_file = fopen("diary.txt", "w");

    // Write new entries to diary file
    for (int i = 0; i < max_entries; i++) {
        fprintf(diary_file, "%19s %255s\n", entries[i].date, entries[i].entry);
    }

    // Close diary file
    fclose(diary_file);
}

// Main function
int main() {
    // Initialize diary entries
    diary_entry_t entries[DIARY_MAX_ENTRIES];
    int num_entries = 0;

    // Read diary entries from file
    read_diary(entries, DIARY_MAX_ENTRIES);

    // Display diary entries
    for (int i = 0; i < num_entries; i++) {
        printf("%d. %s\n", i + 1, entries[i].entry);
    }

    // Add new diary entry
    char new_entry[ENTRY_MAX_LENGTH];
    printf("Add a new entry: ");
    fgets(new_entry, sizeof(new_entry), stdin);

    // Write new entry to diary file
    write_diary(entries, DIARY_MAX_ENTRIES);

    return 0;
}