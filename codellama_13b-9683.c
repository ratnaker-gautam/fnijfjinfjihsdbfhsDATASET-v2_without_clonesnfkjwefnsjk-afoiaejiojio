//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: ephemeral
// Unique C Digital Diary example program in ephemeral style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the diary entry structure
typedef struct {
    char title[256];
    char body[1024];
    time_t timestamp;
} DiaryEntry;

// Define the diary structure
typedef struct {
    DiaryEntry entries[100];
    int num_entries;
} Diary;

// Initialize the diary
void init_diary(Diary* diary) {
    diary->num_entries = 0;
}

// Add a diary entry
void add_entry(Diary* diary, const char* title, const char* body) {
    // Get the current timestamp
    time_t timestamp = time(NULL);

    // Add the entry to the diary
    DiaryEntry entry;
    entry.timestamp = timestamp;
    strcpy(entry.title, title);
    strcpy(entry.body, body);
    diary->entries[diary->num_entries++] = entry;
}

// Print all diary entries
void print_entries(Diary* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s: %s\n", diary->entries[i].title, diary->entries[i].body);
    }
}

// Print a single diary entry
void print_entry(Diary* diary, int index) {
    printf("%s: %s\n", diary->entries[index].title, diary->entries[index].body);
}

// Delete a diary entry
void delete_entry(Diary* diary, int index) {
    // Shift the remaining entries to fill the gap
    for (int i = index; i < diary->num_entries - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }

    // Decrement the number of entries
    diary->num_entries--;
}

int main() {
    // Initialize the diary
    Diary diary;
    init_diary(&diary);

    // Add some diary entries
    add_entry(&diary, "Hello World!", "This is my first diary entry.");
    add_entry(&diary, "Goodbye World!", "This is my last diary entry.");

    // Print all diary entries
    print_entries(&diary);

    // Print a single diary entry
    print_entry(&diary, 0);

    // Delete a diary entry
    delete_entry(&diary, 0);

    // Print all diary entries again
    print_entries(&diary);

    return 0;
}