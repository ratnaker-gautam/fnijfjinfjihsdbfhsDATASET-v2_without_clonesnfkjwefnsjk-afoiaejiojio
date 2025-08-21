//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the maximum number of diary entries
#define MAX_ENTRIES 100

// Define the structure of a diary entry
typedef struct {
    time_t timestamp;
    char *text;
} DiaryEntry;

// Define the structure of a digital diary
typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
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

// Add a new entry to a digital diary
int add_diary_entry(DigitalDiary *diary, char *text) {
    if (diary->num_entries == MAX_ENTRIES) {
        return -1;
    }

    DiaryEntry *entry = &diary->entries[diary->num_entries];

    entry->timestamp = time(NULL);
    entry->text = malloc(strlen(text) + 1);
    if (entry->text == NULL) {
        return -1;
    }

    strcpy(entry->text, text);

    diary->num_entries++;

    return 0;
}

// Print the entries of a digital diary
void print_digital_diary(DigitalDiary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        DiaryEntry *entry = &diary->entries[i];

        printf("Entry %d:\n", i + 1);
        printf("Timestamp: %s\n", ctime(&entry->timestamp));
        printf("Text: %s\n\n", entry->text);
    }
}

// Free the memory allocated for a digital diary
void free_digital_diary(DigitalDiary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        DiaryEntry *entry = &diary->entries[i];

        free(entry->text);
    }

    free(diary);
}

int main() {
    // Create a new digital diary
    DigitalDiary *diary = create_digital_diary();
    if (diary == NULL) {
        return 1;
    }

    // Add some entries to the diary
    add_diary_entry(diary, "This is my first diary entry.");
    add_diary_entry(diary, "I'm so excited to be able to write down my thoughts and feelings in a safe and private place.");
    add_diary_entry(diary, "I hope that this diary will help me to grow and learn about myself.");

    // Print the entries of the diary
    print_digital_diary(diary);

    // Free the memory allocated for the diary
    free_digital_diary(diary);

    return 0;
}