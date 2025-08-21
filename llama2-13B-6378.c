//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 100

struct entry {
    char date[20];
    char description[100];
};

int main() {
    struct entry entries[MAX_ENTRIES];
    int i, j;

    // Initialize the array with some default values
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(entries[i].date, "None");
        entries[i].description[0] = '\0';
    }

    // Ask the user for the current date and description
    printf("What is the current date? ");
    fgets(entries[0].date, 20, stdin);
    printf("What is your description for today? ");
    fgets(entries[0].description, 100, stdin);

    // Add the entry to the array
    entries[0].date[strcspn(entries[0].date, "\n")] = '\0';
    entries[0].description[strcspn(entries[0].description, "\n")] = '\0';
    for (i = 1; i < MAX_ENTRIES; i++) {
        strcpy(entries[i].date, entries[i-1].date);
        strcpy(entries[i].description, entries[i-1].description);
    }

    // Print the entries
    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("Date: %s\nDescription: %s\n\n", entries[i].date, entries[i].description);
    }

    // Ask the user if they want to add more entries
    printf("Do you want to add more entries? (y/n): ");
    char response[2];
    fgets(response, 2, stdin);
    if (response[0] == 'y') {
        // Add more entries
        for (i = 0; i < MAX_ENTRIES; i++) {
            printf("Add entry %d: ", i+1);
            fgets(entries[i].date, 20, stdin);
            printf("Add description for %s: ", entries[i].date);
            fgets(entries[i].description, 100, stdin);
        }
        // Print the updated entries
        for (i = 0; i < MAX_ENTRIES; i++) {
            printf("Date: %s\nDescription: %s\n\n", entries[i].date, entries[i].description);
        }
    } else {
        // End the program
        printf("Exiting program...\n");
    }

    return 0;
}