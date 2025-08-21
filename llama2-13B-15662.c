//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_ENTRIES 10
#define MAX_NAME_LENGTH 20
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry_t;

diary_entry_t diary[DIARY_ENTRIES];
int current_entry = 0;

void init_diary() {
    int i;
    for (i = 0; i < DIARY_ENTRIES; i++) {
        strcpy(diary[i].name, "Unknown");
        strcpy(diary[i].entry, "");
    }
}

void add_entry() {
    int i;
    for (i = 0; i < DIARY_ENTRIES; i++) {
        if (strcmp(diary[i].name, current_entry) == 0) {
            break;
        }
    }
    if (i == DIARY_ENTRIES) {
        // No more entries, add a new one
        strcpy(diary[i].name, current_entry);
        strcpy(diary[i].entry, "");
    }
    // Update the current entry
    current_entry = diary[i].name;
}

void display_entry() {
    int i;
    for (i = 0; i < DIARY_ENTRIES; i++) {
        if (strcmp(diary[i].name, current_entry) == 0) {
            printf("%s: %s\n", diary[i].name, diary[i].entry);
            break;
        }
    }
}

void edit_entry() {
    int i;
    for (i = 0; i < DIARY_ENTRIES; i++) {
        if (strcmp(diary[i].name, current_entry) == 0) {
            printf("Editing %s\n", diary[i].name);
            // Prompt the user to enter a new entry
            char new_entry[MAX_ENTRY_LENGTH];
            printf("New entry: ");
            fgets(new_entry, MAX_ENTRY_LENGTH, stdin);
            strcpy(diary[i].entry, new_entry);
            break;
        }
    }
}

int main() {
    init_diary();

    while (1) {
        // Display the current entry
        display_entry();

        // Ask the user if they want to add a new entry
        printf("Add a new entry? (y/n): ");
        char answer[2];
        fgets(answer, 2, stdin);
        if (answer[0] == 'y') {
            // Add a new entry
            add_entry();
        } else if (answer[0] == 'e') {
            // Edit the current entry
            edit_entry();
        } else {
            break;
        }
    }

    return 0;
}