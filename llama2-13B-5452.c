//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 50
#define ENTRY_SIZE 100

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry;

// Array to store diary entries
diary_entry diary[MAX_ENTRIES];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i = 0;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(diary[i].date, date) > 0) break;
    }
    if (i == MAX_ENTRIES) {
        printf("Error: Diary is full, cannot add new entry\n");
        return;
    }
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
}

// Function to display all diary entries
void display_entries() {
    int i = 0;
    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("%d. %s\n", i + 1, diary[i].date);
        printf("    %s\n", diary[i].entry);
    }
}

// Function to delete an entry
void delete_entry(int index) {
    if (index < 0 || index >= MAX_ENTRIES) {
        printf("Error: Invalid index\n");
        return;
    }
    strcpy(diary[index].date, "");
    strcpy(diary[index].entry, "");
}

// Main function
int main() {
    // Initialize diary entries
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }

    // Add some diary entries
    add_entry("2022-01-01", "Started new project");
    add_entry("2022-01-02", "Met with team to discuss project plan");
    add_entry("2022-01-03", "Worked on project tasks");

    // Display all diary entries
    display_entries();

    // Delete an entry
    delete_entry(1);

    // Display all diary entries again
    display_entries();

    return 0;
}