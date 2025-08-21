//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 100

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[MAX_ENTRIES];

// Function to add a new entry
void add_entry(char *date, char *entry) {
    int i = 0;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            break;
        }
    }
    if (i == MAX_ENTRIES) {
        printf("Error: No more space available in the diary.\n");
        return;
    }
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
}

// Function to display the diary
void display_diary() {
    int i = 0;
    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    // Ask the user for the date and entry
    printf("Enter the date (YYYY-MM-DD): ");
    char date[20];
    scanf("%19s", date);
    printf("Enter the entry: ");
    char entry[ENTRY_SIZE];
    scanf("%99s", entry);

    // Add the entry to the diary
    add_entry(date, entry);

    // Display the diary
    display_diary();

    return 0;
}