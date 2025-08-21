//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of entries in the diary
#define MAX_ENTRIES 100

// Define the maximum length of an entry
#define MAX_ENTRY_LENGTH 1000

// Define the structure of a diary entry
typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

// Define the structure of the digital diary
typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int num_entries;
} DigitalDiary;

// Create a new digital diary
DigitalDiary* create_diary() {
    DigitalDiary* diary = malloc(sizeof(DigitalDiary));
    diary->num_entries = 0;
    return diary;
}

// Add an entry to the digital diary
void add_entry(DigitalDiary* diary, char* entry) {
    // Get the current timestamp
    time_t timestamp = time(NULL);

    // Create a new diary entry
    DiaryEntry new_entry = {
        .timestamp = timestamp,
        .entry = entry
    };

    // Add the new entry to the diary
    diary->entries[diary->num_entries] = new_entry;
    diary->num_entries++;
}

// Print the entries in the digital diary
void print_entries(DigitalDiary* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        // Get the timestamp and entry for the current entry
        time_t timestamp = diary->entries[i].timestamp;
        char* entry = diary->entries[i].entry;

        // Convert the timestamp to a human-readable format
        struct tm* time_info = localtime(&timestamp);
        char* time_string = asctime(time_info);

        // Print the entry
        printf("%s: %s\n", time_string, entry);
    }
}

// Free the memory allocated for the digital diary
void destroy_diary(DigitalDiary* diary) {
    free(diary);
}

// Main function
int main() {
    // Create a new digital diary
    DigitalDiary* diary = create_diary();

    // Add some entries to the diary
    add_entry(diary, "Today, I went for a walk in the park.");
    add_entry(diary, "I saw a beautiful sunset last night.");
    add_entry(diary, "I'm feeling grateful for all the good things in my life.");

    // Print the entries in the diary
    print_entries(diary);

    // Free the memory allocated for the diary
    destroy_diary(diary);

    return 0;
}