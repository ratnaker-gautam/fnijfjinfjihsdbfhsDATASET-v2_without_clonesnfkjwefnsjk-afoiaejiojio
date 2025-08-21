//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 256

// Structure to store diary entries
typedef struct {
    char date[20];  // Date of the entry (YYYY-MM-DD)
    char entry[ENTRY_SIZE];  // Entry text
} diary_entry_t;

// Function to read and write diary entries
void read_diary(diary_entry_t *entries, int size) {
    FILE *file = fopen("diary.txt", "r");
    if (file == NULL) {
        perror("Error opening diary file");
        return;
    }

    for (int i = 0; i < size; i++) {
        fscanf(file, "%19s%255s", entries[i].date, entries[i].entry);
    }

    fclose(file);
}

void write_diary(diary_entry_t *entries, int size) {
    FILE *file = fopen("diary.txt", "w");
    if (file == NULL) {
        perror("Error opening diary file");
        return;
    }

    for (int i = 0; i < size; i++) {
        fprintf(file, "%s\n%s", entries[i].date, entries[i].entry);
    }

    fclose(file);
}

// Function to add a new diary entry
void add_entry(diary_entry_t *entries, int size) {
    // Get the current date and time
    time_t now = time(NULL);
    struct tm *current_time = localtime(&now);
    strftime(entries[size].date, 20, "%Y-%m-%d", current_time);

    // Get the user's entry text
    printf("What's your entry for today? ");
    fgets(entries[size].entry, ENTRY_SIZE, stdin);

    // Add the entry to the array
    entries[size].entry[strcspn(entries[size].entry, "\n")] = '\0';
    size++;
}

int main() {
    // Initialize the diary array
    diary_entry_t entries[DIARY_SIZE];
    read_diary(entries, DIARY_SIZE);

    // Display the current diary entries
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%2d: %s\n", i + 1, entries[i].entry);
    }

    // Add a new entry
    add_entry(entries, DIARY_SIZE);

    // Write the updated diary to disk
    write_diary(entries, DIARY_SIZE);

    return 0;
}