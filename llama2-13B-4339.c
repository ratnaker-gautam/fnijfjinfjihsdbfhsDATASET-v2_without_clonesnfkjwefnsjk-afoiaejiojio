//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DIARY_SIZE 1024
#define MAX_ENTRY_SIZE 256

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[MAX_ENTRY_SIZE];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[50];

// Function to print diary entries
void print_diary() {
    int i;
    for (i = 0; i < sizeof(diary) / sizeof(diary_entry_t); i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i;
    for (i = 0; i < sizeof(diary) / sizeof(diary_entry_t); i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            break;
        }
    }
    if (i == sizeof(diary) / sizeof(diary_entry_t)) {
        printf("Error: No more space in diary\n");
        return;
    }
}

// Function to delete an entry
void delete_entry(char *date) {
    int i;
    for (i = 0; i < sizeof(diary) / sizeof(diary_entry_t); i++) {
        if (strcmp(diary[i].date, date) == 0) {
            break;
        }
    }
    if (i == sizeof(diary) / sizeof(diary_entry_t)) {
        printf("Error: Entry not found\n");
        return;
    }
    memset(diary[i].entry, 0, MAX_ENTRY_SIZE);
}

// Function to check if an entry exists
int entry_exists(char *date) {
    int i;
    for (i = 0; i < sizeof(diary) / sizeof(diary_entry_t); i++) {
        if (strcmp(diary[i].date, date) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char date[20];
    char entry[MAX_ENTRY_SIZE];

    // Initialize diary
    for (int i = 0; i < sizeof(diary) / sizeof(diary_entry_t); i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }

    // Add some entries
    add_entry("2022-01-01", "First entry");
    add_entry("2022-01-02", "Second entry");
    add_entry("2022-01-03", "Third entry");

    // Print diary
    print_diary();

    // Delete an entry
    delete_entry("2022-01-02");

    // Check if an entry exists
    if (entry_exists("2022-01-02")) {
        printf("Entry exists\n");
    } else {
        printf("Entry does not exist\n");
    }

    return 0;
}