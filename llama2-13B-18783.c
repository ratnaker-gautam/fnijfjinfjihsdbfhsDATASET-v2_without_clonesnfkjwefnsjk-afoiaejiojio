//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 10
#define MAX_LENGTH 256

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[MAX_LENGTH];
} diary_entry_t;

// Function to print a grateful message
void print_grateful_message(void) {
    printf(" Today, I am grateful for: \n");
}

// Function to print a diary entry
void print_diary_entry(diary_entry_t entry) {
    printf("%s - %s \n", entry.date, entry.entry);
}

// Function to add a new diary entry
void add_diary_entry(diary_entry_t *entries, int *num_entries, char *date, char *entry) {
    int i;
    for (i = 0; i < *num_entries; i++) {
        if (strcmp(entries[i].date, date) == 0) {
            break;
        }
    }
    if (i == *num_entries) {
        // Add a new entry
        entries[*num_entries] = (diary_entry_t) {
            .date = date,
            .entry = entry
        };
        (*num_entries)++;
    }
}

int main(void) {
    // Array to store diary entries
    diary_entry_t entries[MAX_ENTRIES];
    int num_entries = 0;

    // Set up the diary
    for (int i = 0; i < MAX_ENTRIES; i++) {
        entries[i].date[0] = '\0';
        entries[i].entry[0] = '\0';
    }

    // Add diary entries
    add_diary_entry(entries, &num_entries, "Today", "I am grateful for the sunshine and fresh air");
    add_diary_entry(entries, &num_entries, "Yesterday", "I am grateful for my supportive family and friends");
    add_diary_entry(entries, &num_entries, "Tomorrow", "I am grateful for the opportunity to learn and grow");

    // Print the diary entries
    for (int i = 0; i < num_entries; i++) {
        print_diary_entry(entries[i]);
    }

    // Print a grateful message
    print_grateful_message();

    return 0;
}