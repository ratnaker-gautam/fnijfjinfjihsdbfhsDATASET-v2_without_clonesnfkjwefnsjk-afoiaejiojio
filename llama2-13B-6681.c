//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: medieval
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

// Function to print diary entry
void print_entry(diary_entry_t *entry) {
    printf("--- %s ---\n", entry->date);
    printf("%s\n", entry->entry);
}

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    diary_entry_t *new_entry = (diary_entry_t *)malloc(sizeof(diary_entry_t));
    strcpy(new_entry->date, date);
    strcpy(new_entry->entry, entry);
    // Insert the new entry at the end of the array
    int index = DIARY_SIZE - 1;
    while (index > 0 && strcmp(diary[index].date, date) > 0) {
        index--;
    }
    diary[index + 1] = *new_entry;
}

// Function to display the diary
void display_diary() {
    for (int i = 0; i < DIARY_SIZE; i++) {
        print_entry(&diary[i]);
    }
}

// Main function
int main() {
    // Initialize the diary
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }

    // Add some entries
    add_entry("Yesterdae", "Went to the market and bought some veggies");
    add_entry("Today", "Went on a quest and slew a dragon");
    add_entry("Tomorrow", "Will go to the castle and meet the king");

    // Display the diary
    display_diary();

    return 0;
}