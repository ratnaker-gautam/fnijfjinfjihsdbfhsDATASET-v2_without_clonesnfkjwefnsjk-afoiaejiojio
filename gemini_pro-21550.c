//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the maximum number of diary entries
#define MAX_ENTRIES 100

// Define the structure of a diary entry
typedef struct {
    char *title;
    char *content;
    time_t timestamp;
} DiaryEntry;

// Define the structure of the digital diary
typedef struct {
    DiaryEntry *entries[MAX_ENTRIES];
    int num_entries;
} DigitalDiary;

// Create a new digital diary
DigitalDiary *create_digital_diary() {
    DigitalDiary *diary = malloc(sizeof(DigitalDiary));
    if (diary == NULL) {
        return NULL;
    }

    diary->num_entries = 0;

    return diary;
}

// Add a new entry to the digital diary
int add_entry(DigitalDiary *diary, char *title, char *content) {
    if (diary->num_entries >= MAX_ENTRIES) {
        return -1;
    }

    DiaryEntry *entry = malloc(sizeof(DiaryEntry));
    if (entry == NULL) {
        return -1;
    }

    entry->title = strdup(title);
    entry->content = strdup(content);
    entry->timestamp = time(NULL);

    diary->entries[diary->num_entries++] = entry;

    return 0;
}

// Edit an existing entry in the digital diary
int edit_entry(DigitalDiary *diary, int index, char *title, char *content) {
    if (index < 0 || index >= diary->num_entries) {
        return -1;
    }

    DiaryEntry *entry = diary->entries[index];

    free(entry->title);
    free(entry->content);

    entry->title = strdup(title);
    entry->content = strdup(content);

    return 0;
}

// Delete an existing entry from the digital diary
int delete_entry(DigitalDiary *diary, int index) {
    if (index < 0 || index >= diary->num_entries) {
        return -1;
    }

    DiaryEntry *entry = diary->entries[index];

    free(entry->title);
    free(entry->content);

    free(entry);

    for (int i = index; i < diary->num_entries - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }

    diary->num_entries--;

    return 0;
}

// Print all the entries in the digital diary
void print_entries(DigitalDiary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        DiaryEntry *entry = diary->entries[i];

        printf("Title: %s\n", entry->title);
        printf("Content: %s\n", entry->content);
        printf("Timestamp: %s\n\n", ctime(&entry->timestamp));
    }
}

// Free the memory allocated for the digital diary
void free_digital_diary(DigitalDiary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        DiaryEntry *entry = diary->entries[i];

        free(entry->title);
        free(entry->content);

        free(entry);
    }

    free(diary);
}

// Main function
int main() {
    // Create a new digital diary
    DigitalDiary *diary = create_digital_diary();

    // Add some entries to the digital diary
    add_entry(diary, "My First Entry", "This is my first entry in my digital diary.");
    add_entry(diary, "My Second Entry", "This is my second entry in my digital diary.");
    add_entry(diary, "My Third Entry", "This is my third entry in my digital diary.");

    // Print all the entries in the digital diary
    print_entries(diary);

    // Edit the first entry in the digital diary
    edit_entry(diary, 0, "My First Entry (Edited)", "This is my first entry in my digital diary (edited).");

    // Delete the second entry in the digital diary
    delete_entry(diary, 1);

    // Print all the entries in the digital diary
    print_entries(diary);

    // Free the memory allocated for the digital diary
    free_digital_diary(diary);

    return 0;
}