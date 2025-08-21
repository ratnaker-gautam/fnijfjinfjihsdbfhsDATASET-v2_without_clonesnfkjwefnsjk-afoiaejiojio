//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 30
#define MAX_NAME_LEN 20
#define MAX_QUOTE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char entry[100];
    char mood;
    char quote[MAX_QUOTE_LEN];
} diary_entry_t;

diary_entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void init_diary() {
    // Initialize the diary entries
    for (int i = 0; i < MAX_ENTRIES; i++) {
        entries[i].name[0] = '\0';
        entries[i].entry[0] = '\0';
        entries[i].mood = ' ';
        entries[i].quote[0] = '\0';
    }
}

void add_entry() {
    // Get the user's name and entry
    printf("What's your name? ");
    fgets(entries[curr_entry].name, MAX_NAME_LEN, stdin);
    printf("What's your entry? ");
    fgets(entries[curr_entry].entry, 100, stdin);

    // Set the mood and quote
    printf("How do you feel today? (type 'h' for happy, 's' for sad, 'a' for angry)\n");
    char mood = getchar();
    if (mood == 'h') {
        entries[curr_entry].mood = 'H';
    } else if (mood == 's') {
        entries[curr_entry].mood = 'S';
    } else if (mood == 'a') {
        entries[curr_entry].mood = 'A';
    } else {
        entries[curr_entry].mood = '?';
    }

    // Get the daily quote
    printf("Here's your daily quote: ");
    fgets(entries[curr_entry].quote, MAX_QUOTE_LEN, stdin);

    // Increment the current entry
    curr_entry++;
    if (curr_entry >= MAX_ENTRIES) {
        curr_entry = 0;
    }
}

void view_diary() {
    // Print the diary entries
    printf("RetroDiary - Day %d\n", curr_entry);
    for (int i = 0; i < MAX_ENTRIES; i++) {
        printf("--- %s (%c) ---\n", entries[i].name, entries[i].mood);
        printf("%s\n", entries[i].entry);
        printf("--- %s (%c) ---\n\n", entries[i].quote, entries[i].mood);
    }
}

int main() {
    init_diary();

    while (1) {
        // Add a new entry
        add_entry();

        // View the diary
        view_diary();

        // Ask the user if they want to continue
        printf("Do you want to continue? (type 'y' for yes, 'n' for no)\n");
        char cont = getchar();
        if (cont == 'n') {
            break;
        }
    }

    return 0;
}