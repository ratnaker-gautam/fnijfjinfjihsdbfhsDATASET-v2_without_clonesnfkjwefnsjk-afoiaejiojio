//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants
#define DIARY_ENTRIES 10
#define MAX_LENGTH 256
#define DAY_STRING "Today is: "
#define DATE_FORMAT "%m/%d/%Y"

// Structure to store diary entries
typedef struct {
    char date[20];  // Date in the format of "mm/dd/yy"
    char entry[MAX_LENGTH];  // Entry text
} diary_entry_t;

// Function to read and write diary entries
void read_diary(diary_entry_t entries[], int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        // Read the date and entry text from the user
        printf("Entry %d: ", i + 1);
        fgets(entries[i].date, sizeof(entries[i].date), stdin);
        fgets(entries[i].entry, sizeof(entries[i].entry), stdin);
    }
}

// Function to print the diary entries
void print_diary(diary_entry_t entries[], int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s\n", entries[i].date);
        printf("--- %s ---\n", entries[i].entry);
    }
}

// Function to add a new diary entry
void add_entry(diary_entry_t *entries, int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strlen(entries[i].entry) == 0) {
            break;
        }
    }
    if (i == num_entries) {
        // No more space, so reallocate the array
        diary_entry_t *new_entries = realloc(entries, (num_entries + 1) * sizeof(diary_entry_t));
        if (new_entries == NULL) {
            printf("Error: Reallocation failed\n");
            return;
        }
        entries = new_entries;
        num_entries++;
    }
    // Get the current date and time
    time_t now = time(NULL);
    struct tm *time_info = localtime(&now);
    strftime(entries[i].date, sizeof(entries[i].date), DATE_FORMAT, time_info);
    entries[i].entry[0] = '\0';  // Initialize the entry text
    printf("Added new entry for %s\n", entries[i].date);
}

int main() {
    // Define the diary entries array
    diary_entry_t entries[DIARY_ENTRIES];

    // Read the diary entries from the user
    read_diary(entries, DIARY_ENTRIES);

    // Print the diary entries
    print_diary(entries, DIARY_ENTRIES);

    // Add a new diary entry
    add_entry(entries, DIARY_ENTRIES);

    return 0;
}