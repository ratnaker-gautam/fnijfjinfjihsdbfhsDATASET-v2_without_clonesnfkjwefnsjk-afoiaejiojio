//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

// Define the entry structure
typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} Entry;

// Define the diary structure
typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Diary;

// Create a new diary
Diary* create_diary() {
    Diary* diary = (Diary*)malloc(sizeof(Diary));
    if (diary == NULL) {
        return NULL;
    }
    diary->num_entries = 0;
    return diary;
}

// Add an entry to the diary
void add_entry(Diary* diary, Entry entry) {
    if (diary->num_entries == MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }
    diary->entries[diary->num_entries] = entry;
    diary->num_entries++;
}

// Print the diary
void print_diary(Diary* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s", ctime(&diary->entries[i].timestamp));
        printf("%s\n", diary->entries[i].entry);
    }
}

// Free the diary
void free_diary(Diary* diary) {
    free(diary);
}

// Main function
int main() {
    // Create a new diary
    Diary* diary = create_diary();

    // Add some entries to the diary
    Entry entry1;
    time(&entry1.timestamp);
    strcpy(entry1.entry, "This is my first entry.");
    add_entry(diary, entry1);

    Entry entry2;
    time(&entry2.timestamp);
    strcpy(entry2.entry, "This is my second entry.");
    add_entry(diary, entry2);

    // Print the diary
    print_diary(diary);

    // Free the diary
    free_diary(diary);

    return 0;
}