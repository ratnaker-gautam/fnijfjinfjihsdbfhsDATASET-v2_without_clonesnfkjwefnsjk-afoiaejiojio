//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_FILE "diary.dat"

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[100];
} diary_entry;

// Function to write diary entries to file
void write_diary(diary_entry* entries, int count) {
    FILE* file = fopen(DIARY_FILE, "w");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n%s\n", entries[i].date, entries[i].entry);
    }
    fclose(file);
}

// Function to read diary entries from file
diary_entry* read_diary(int* count) {
    FILE* file = fopen(DIARY_FILE, "r");
    diary_entry* entries = malloc(sizeof(diary_entry) * (*count));
    int i = 0;
    while (fscanf(file, "%19s %99s\n", entries[i].date, entries[i].entry) == 2) {
        i++;
    }
    fclose(file);
    *count = i;
    return entries;
}

// Main function
int main() {
    // Initialize diary entries
    diary_entry* entries = NULL;
    int count = 0;

    // Read diary entries from file
    entries = read_diary(&count);

    // Print diary entries
    for (int i = 0; i < count; i++) {
        printf("%s\n%s\n", entries[i].date, entries[i].entry);
    }

    // Add new diary entry
    printf("Adding new diary entry...\n");
    char date[20];
    char entry[100];
    printf("Enter date (YYYY-MM-DD): ");
    fgets(date, 20, stdin);
    printf("Enter entry: ");
    fgets(entry, 100, stdin);
    diary_entry new_entry = {date, entry};
    entries = realloc(entries, (count + 1) * sizeof(diary_entry));
    entries[count] = new_entry;
    count++;

    // Write diary entries to file
    write_diary(entries, count);

    // Free memory
    free(entries);

    return 0;
}