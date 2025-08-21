//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DIARY_SIZE 10000
#define MAX_ENTRY_SIZE 256

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[MAX_ENTRY_SIZE];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[MAX_DIARY_SIZE];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i = 0;
    for (i = 0; i < MAX_DIARY_SIZE; i++) {
        if (strcmp(diary[i].date, date) != 0) {
            break;
        }
    }
    if (i == MAX_DIARY_SIZE) {
        printf("Error: Diary is full, cannot add new entry.\n");
        return;
    }
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
}

// Function to display the diary entries
void display_entries() {
    int i = 0;
    for (i = 0; i < MAX_DIARY_SIZE; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

// Function to check if the diary is locked
int is_locked() {
    return (diary[0].entry[0] == 'L');
}

// Function to lock the diary
void lock_diary() {
    diary[0].entry[0] = 'L';
}

// Function to unlock the diary
void unlock_diary() {
    diary[0].entry[0] = 'U';
}

int main() {
    // Initialize the diary
    for (int i = 0; i < MAX_DIARY_SIZE; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }

    // Add some sample entries
    add_entry("2022-01-01", "Today was a great day!");
    add_entry("2022-01-02", "I went to the park and saw a squirrel!");
    add_entry("2022-01-03", "I had a delicious breakfast!");

    // Display the diary entries
    display_entries();

    // Lock the diary
    lock_diary();

    // Add another entry while the diary is locked
    add_entry("2022-01-04", "I went to the store and bought some milk!");

    // Unlock the diary
    unlock_diary();

    // Display the diary entries again
    display_entries();

    return 0;
}