//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

struct entry {
    char date[20];
    char entry[MAX_LENGTH];
};

int main() {
    struct entry entries[MAX_ENTRIES];
    int i, j;

    // Initialize the array of entries
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(entries[i].date, "");
        strcpy(entries[i].entry, "");
    }

    // Get the current date and time
    time_t now = time(NULL);
    struct tm *current_time = localtime(&now);
    strftime(entries[0].date, sizeof(entries[0].date), "%Y-%m-%d", current_time);

    // Print the current entry
    printf("Current Entry: %s\n", entries[0].entry);

    // Add a new entry
    printf("Add a new entry: ");
    fgets(entries[1].entry, MAX_LENGTH, stdin);
    strcpy(entries[1].date, entries[0].date);

    // Loop through the array of entries and print each one
    for (i = 1; i < MAX_ENTRIES; i++) {
        printf("%d. %s\n", i, entries[i].entry);
    }

    // Ask the user if they want to add another entry
    printf("Do you want to add another entry? (y/n): ");
    char response = getchar();

    // Loop through the array of entries and print each one if the user wants to add another entry
    if (response == 'y' || response == 'Y') {
        for (i = 1; i < MAX_ENTRIES; i++) {
            printf("%d. %s\n", i, entries[i].entry);
        }
        printf("Add another entry: ");
        fgets(entries[i].entry, MAX_LENGTH, stdin);
        strcpy(entries[i].date, entries[i - 1].date);
        i++;
    }

    // Print the current entry
    printf("Current Entry: %s\n", entries[0].entry);

    return 0;
}