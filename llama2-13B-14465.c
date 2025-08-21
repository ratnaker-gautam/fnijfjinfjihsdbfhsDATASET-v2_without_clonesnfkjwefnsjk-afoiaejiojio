//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_MAX_ENTRIES 10
#define ENTRY_LENGTH 100

// Structure to hold diary entries
typedef struct {
    char date[20];
    char entry[ENTRY_LENGTH];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[DIARY_MAX_ENTRIES];

// Function to add a new entry to the diary
void add_entry(char *date, char *entry) {
    int i = 0;

    // Check if the current date is already in the diary
    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            break;
        }
    }

    // If the date is not in the diary, add it
    if (i == DIARY_MAX_ENTRIES) {
        printf("Error: Diary is full, cannot add new entry\n");
        return;
    }

    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
}

// Function to display the diary entries
void display_entries() {
    int i = 0;

    printf("Here are my diary entries for the past week:\n");

    for (i = 0; i < DIARY_MAX_ENTRIES; i++) {
        printf("%d) %s\n", i + 1, diary[i].entry);
    }
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    // Initialize the diary
    for (int i = 0; i < DIARY_MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }

    // Add some entries
    add_entry("Monday", "Went to the gym and did a killer workout");
    add_entry("Tuesday", "Had a meeting with my boss and got a promotion");
    add_entry("Wednesday", "Went on a date with my crush and had a great time");
    add_entry("Thursday", "Learned a new programming language and solved a difficult problem");
    add_entry("Friday", "Went to the beach and relaxed with my friends");
    add_entry("Saturday", "Slept in and watched a marathon of my favorite TV show");
    add_entry("Sunday", "Went to church and had brunch with my family");

    // Display the diary entries
    display_entries();

    return 0;
}