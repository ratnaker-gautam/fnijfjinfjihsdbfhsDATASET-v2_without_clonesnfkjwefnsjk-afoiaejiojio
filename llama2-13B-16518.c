//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 256

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[DIARY_SIZE];

// Function to add a new entry to the diary
void add_entry(char *date, char *entry) {
    int i = 0;
    // Find the first empty slot in the array
    for (i = 0; i < DIARY_SIZE; i++) {
        if (diary[i].date[0] == '\0') {
            break;
        }
    }
    // If no empty slots found, wrap around to the beginning of the array
    if (i == DIARY_SIZE) {
        i = 0;
    }
    // Copy the date and entry into the slot
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
}

// Function to print all entries in the diary
void print_diary() {
    int i = 0;
    for (i = 0; i < DIARY_SIZE; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    // Initialize the diary array
    for (int i = 0; i < DIARY_SIZE; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }

    // Add some sample entries
    add_entry("January 1st", "New Year's Day");
    add_entry("January 10th", "First snowfall of the season");
    add_entry("February 14th", "Valentine's Day");

    // Print the diary
    print_diary();

    return 0;
}