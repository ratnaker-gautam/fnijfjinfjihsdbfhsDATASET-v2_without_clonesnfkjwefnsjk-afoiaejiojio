//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the maximum number of diary entries
#define MAX_ENTRIES 100

// Define the structure of a diary entry
typedef struct {
    char date[11];
    char time[9];
    char title[64];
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
void add_entry(DigitalDiary* diary, DiaryEntry* entry) {
    if (diary->num_entries < MAX_ENTRIES) {
        diary->entries[diary->num_entries] = *entry;
        diary->num_entries++;
    } else {
        printf("Error: Diary is full.\n");
    }
}

// Print the entries in the digital diary
void print_entries(DigitalDiary* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("Entry %d:\n", i + 1);
        printf("Date: %s\n", diary->entries[i].date);
        printf("Time: %s\n", diary->entries[i].time);
        printf("Title: %s\n", diary->entries[i].title);
        printf("Entry: %s\n\n", diary->entries[i].entry);
    }
}

// Search for an entry in the digital diary by title
DiaryEntry* search_entry(DigitalDiary* diary, char* title) {
    for (int i = 0; i < diary->num_entries; i++) {
        if (strcmp(diary->entries[i].title, title) == 0) {
            return &diary->entries[i];
        }
    }
    return NULL;
}

// Delete an entry from the digital diary by title
void delete_entry(DigitalDiary* diary, char* title) {
    for (int i = 0; i < diary->num_entries; i++) {
        if (strcmp(diary->entries[i].title, title) == 0) {
            for (int j = i + 1; j < diary->num_entries; j++) {
                diary->entries[j - 1] = diary->entries[j];
            }
            diary->num_entries--;
            return;
        }
    }
    printf("Error: Entry not found.\n");
}

// Save the digital diary to a file
void save_diary(DigitalDiary* diary, char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }
    for (int i = 0; i < diary->num_entries; i++) {
        fprintf(file, "%s %s %s %s\n", diary->entries[i].date, diary->entries[i].time, diary->entries[i].title, diary->entries[i].entry);
    }
    fclose(file);
}

// Load the digital diary from a file
DigitalDiary* load_diary(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return NULL;
    }
    DigitalDiary* diary = create_diary();
    while (!feof(file)) {
        DiaryEntry entry;
        fscanf(file, "%s %s %s %[^\n]\n", entry.date, entry.time, entry.title, entry.entry);
        add_entry(diary, &entry);
    }
    fclose(file);
    return diary;
}

// Main function
int main() {
    // Create a new digital diary
    DigitalDiary* diary = create_diary();

    // Add some entries to the digital diary
    DiaryEntry entry1 = { "2023-03-08", "10:00:00", "First Entry", "This is my first entry in my digital diary." };
    DiaryEntry entry2 = { "2023-03-09", "11:00:00", "Second Entry", "This is my second entry in my digital diary." };
    DiaryEntry entry3 = { "2023-03-10", "12:00:00", "Third Entry", "This is my third entry in my digital diary." };
    add_entry(diary, &entry1);
    add_entry(diary, &entry2);
    add_entry(diary, &entry3);

    // Print the entries in the digital diary
    print_entries(diary);

    // Search for an entry in the digital diary by title
    DiaryEntry* found_entry = search_entry(diary, "Second Entry");
    if (found_entry != NULL) {
        printf("Found entry:\n");
        printf("Date: %s\n", found_entry->date);
        printf("Time: %s\n", found_entry->time);
        printf("Title: %s\n", found_entry->title);
        printf("Entry: %s\n\n", found_entry->entry);
    } else {
        printf("Error: Entry not found.\n");
    }

    // Delete an entry from the digital diary by title
    delete_entry(diary, "Third Entry");

    // Save the digital diary to a file
    save_diary(diary, "diary.txt");

    // Load the digital diary from a file
    DigitalDiary* loaded_diary = load_diary("diary.txt");

    // Print the entries in the loaded digital diary
    print_entries(loaded_diary);

    // Free the memory allocated for the digital diaries
    free(diary);
    free(loaded_diary);

    return 0;
}