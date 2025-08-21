//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_DIARY_ENTRIES 100
#define MAX_ENTRY_LENGTH 256

// Struct to represent a diary entry
struct diary_entry {
    char date[10];
    char entry[MAX_ENTRY_LENGTH];
};

// Function to read a diary entry from the user
void read_entry(struct diary_entry *entry) {
    printf("Enter a date (YYYY-MM-DD): ");
    fgets(entry->date, 10, stdin);
    printf("Enter an entry: ");
    fgets(entry->entry, MAX_ENTRY_LENGTH, stdin);
}

// Function to write a diary entry to the file
void write_entry(struct diary_entry *entry) {
    FILE *file = fopen("diary.txt", "a");
    fprintf(file, "%s\n", entry->date);
    fprintf(file, "%s\n", entry->entry);
    fclose(file);
}

// Function to display the diary entries
void display_entries(struct diary_entry *entries) {
    for (int i = 0; i < MAX_DIARY_ENTRIES; i++) {
        printf("%d. %s\n", i + 1, entries[i].date);
        printf("%s\n", entries[i].entry);
    }
}

// Main function
int main() {
    struct diary_entry entries[MAX_DIARY_ENTRIES];
    int current_entry = 0;

    // Read the diary entries from the user
    while (1) {
        read_entry(&entries[current_entry]);
        current_entry++;

        // Check if the user wants to add another entry
        printf("Add another entry? (y/n): ");
        char response = getchar();
        if (response == 'n') break;
    }

    // Display the diary entries
    display_entries(entries);

    // Write the diary entries to the file
    for (int i = 0; i < current_entry; i++) {
        write_entry(&entries[i]);
    }

    return 0;
}