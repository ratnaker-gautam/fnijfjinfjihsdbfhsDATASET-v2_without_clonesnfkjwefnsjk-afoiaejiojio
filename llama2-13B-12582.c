//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 10
#define ENTRY_MAX_LENGTH 256

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[ENTRY_MAX_LENGTH];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[DIARY_MAX_ENTRIES];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i = 0;
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            break;
        }
    }
    if (i == DIARY_MAX_ENTRIES) {
        printf("Error: Diary is full, cannot add new entry!\n");
        return;
    }
    strcpy(diary[i].entry, entry);
}

// Function to display the diary entries
void display_entries() {
    int i = 0;
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    // Add some diary entries
    add_entry("Monday", "Woke up late and missed breakfast");
    add_entry("Tuesday", "Had a meeting with the boss and got yelled at");
    add_entry("Wednesday", "Went to the gym and felt like a rockstar");

    // Display the diary entries
    display_entries();

    return 0;
}