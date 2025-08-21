//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 10
#define ENTRY_LENGTH 100

typedef struct {
    char date[10];
    char entry[ENTRY_LENGTH];
} diary_entry_t;

int main() {
    // Create an array to store the diary entries
    diary_entry_t diary[DIARY_MAX_ENTRIES];

    // Initialize the array with some default entries
    for (int i = 0; i < DIARY_MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "Unknown");
        strcpy(diary[i].entry, "No entry yet");
    }

    // Function to add a new diary entry
    void add_entry(char *date, char *entry) {
        int i = 0;
        while (i < DIARY_MAX_ENTRIES && strcmp(diary[i].date, date)) {
            i++;
        }
        if (i < DIARY_MAX_ENTRIES) {
            strcpy(diary[i].date, date);
            strcpy(diary[i].entry, entry);
        } else {
            printf("Error: No more space in diary! :(\n");
        }
    }

    // Function to display the diary entries
    void display_entries() {
        for (int i = 0; i < DIARY_MAX_ENTRIES; i++) {
            printf("[%s] %s\n", diary[i].date, diary[i].entry);
        }
    }

    // Main loop
    while (1) {
        // Ask the user for the date and entry
        printf("What is the date today? ");
        char date[10];
        fgets(date, 10, stdin);
        printf("What is your diary entry for today? ");
        char entry[ENTRY_LENGTH];
        fgets(entry, ENTRY_LENGTH, stdin);

        // Add the entry to the diary
        add_entry(date, entry);

        // Display the diary entries
        display_entries();

        // Ask the user if they want to continue
        printf("Do you want to continue? (y/n): ");
        char cont[2];
        fgets(cont, 2, stdin);
        if (strcmp(cont, "n") != 0) {
            continue;
        }
    }

    return 0;
}