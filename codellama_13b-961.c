//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: energetic
/*
 * Unique C Digital Diary Example Program
 *
 * This program is an example of a digital diary that allows users to
 * create and store their own diary entries.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100

// Structure to hold diary entry information
struct diary_entry {
    char title[50];
    char content[250];
    time_t date;
};

// Function to create a new diary entry
void new_entry(struct diary_entry* entry) {
    // Prompt user for entry title
    printf("Enter a title for your entry: ");
    scanf("%49s", entry->title);

    // Prompt user for entry content
    printf("Enter your entry: ");
    scanf("%249[^\n]", entry->content);

    // Get current time and date
    time_t rawtime;
    struct tm* timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    entry->date = mktime(timeinfo);
}

// Function to display all diary entries
void display_entries(struct diary_entry* entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n", entries[i].title);
        printf("%s\n", entries[i].content);
        printf("Date: %s", ctime(&entries[i].date));
        printf("\n");
    }
}

// Function to save diary entries to file
void save_entries(struct diary_entry* entries, int num_entries) {
    FILE* file = fopen("diary.txt", "w");
    if (file == NULL) {
        printf("Error: unable to open file\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        fprintf(file, "%s\n", entries[i].title);
        fprintf(file, "%s\n", entries[i].content);
        fprintf(file, "Date: %s", ctime(&entries[i].date));
        fprintf(file, "\n");
    }

    fclose(file);
}

// Function to load diary entries from file
void load_entries(struct diary_entry* entries, int* num_entries) {
    FILE* file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("Error: unable to open file\n");
        return;
    }

    int i = 0;
    while (i < MAX_ENTRIES && fscanf(file, "%49s %249[^\n]", entries[i].title, entries[i].content) == 2) {
        fscanf(file, "%s", entries[i].date);
        i++;
    }

    *num_entries = i;

    fclose(file);
}

int main() {
    struct diary_entry entries[MAX_ENTRIES];
    int num_entries = 0;

    // Load diary entries from file
    load_entries(entries, &num_entries);

    // Display all diary entries
    display_entries(entries, num_entries);

    // Create a new diary entry
    new_entry(&entries[num_entries]);
    num_entries++;

    // Save diary entries to file
    save_entries(entries, num_entries);

    return 0;
}