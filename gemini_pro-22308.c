//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1024

// Entry structure
typedef struct {
    char date[11];
    char title[100];
    char entry[MAX_ENTRY_LEN];
} Entry;

// Diary structure
typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Diary;

// Function to create a new diary
Diary* create_diary() {
    Diary* diary = malloc(sizeof(Diary));
    diary->num_entries = 0;
    return diary;
}

// Function to add an entry to the diary
void add_entry(Diary* diary, Entry entry) {
    if (diary->num_entries >= MAX_ENTRIES) {
        printf("Error: Diary is full!\n");
        return;
    }
    diary->entries[diary->num_entries++] = entry;
}

// Function to print the diary
void print_diary(Diary* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("-----------------------------------------\n");
        printf("Date: %s\n", diary->entries[i].date);
        printf("Title: %s\n", diary->entries[i].title);
        printf("Entry: %s\n", diary->entries[i].entry);
    }
}

// Function to search the diary for a specific entry
Entry* search_diary(Diary* diary, char* title) {
    for (int i = 0; i < diary->num_entries; i++) {
        if (strcmp(diary->entries[i].title, title) == 0) {
            return &diary->entries[i];
        }
    }
    return NULL;
}

// Function to delete an entry from the diary
void delete_entry(Diary* diary, char* title) {
    int index = -1;
    for (int i = 0; i < diary->num_entries; i++) {
        if (strcmp(diary->entries[i].title, title) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Error: Entry not found!\n");
        return;
    }
    for (int i = index; i < diary->num_entries - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    diary->num_entries--;
}

// Main function
int main() {
    // Create a new diary
    Diary* diary = create_diary();

    // Add some entries to the diary
    Entry entry1 = {"2023-02-28", "My First Day", "Today was my first day at my new job. I'm so excited to be here!"};
    Entry entry2 = {"2023-03-01", "My Second Day", "Today was my second day at my new job. I'm learning a lot and I'm really enjoying it!"};
    Entry entry3 = {"2023-03-02", "My Third Day", "Today was my third day at my new job. I'm starting to get the hang of things!"};
    add_entry(diary, entry1);
    add_entry(diary, entry2);
    add_entry(diary, entry3);

    // Print the diary
    print_diary(diary);

    // Search for an entry in the diary
    Entry* entry = search_diary(diary, "My Second Day");
    if (entry != NULL) {
        printf("Found entry:\n");
        printf("Date: %s\n", entry->date);
        printf("Title: %s\n", entry->title);
        printf("Entry: %s\n", entry->entry);
    } else {
        printf("Error: Entry not found!\n");
    }

    // Delete an entry from the diary
    delete_entry(diary, "My First Day");
    print_diary(diary);

    // Free the diary
    free(diary);

    return 0;
}