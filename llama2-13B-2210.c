//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000

// Structure to store a diary entry
typedef struct {
    char date[20];  // Date of the entry (YYYY-MM-DD)
    char entry[100]; // Entry text
} diary_entry;

// Function to print the diary entries
void print_diary(diary_entry *diary, int num_entries) {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

// Function to add a new diary entry
void add_entry(diary_entry *diary, char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (diary[i].date[0] == '\0') {
            strcpy(diary[i].date, date);
            strcpy(diary[i].entry, entry);
            break;
        }
    }
    if (i == DIARY_SIZE) {
        printf("Oops! The diary is full!\n");
    }
}

// Main function
int main() {
    diary_entry diary[DIARY_SIZE];
    int num_entries = 0;

    // Initialize the diary
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }

    // Add some entries
    add_entry(diary, "2022-01-01", "Woke up feeling refreshed and ready to tackle the day!");
    add_entry(diary, "2022-01-02", "Had a productive day at work and finished a big project!");
    add_entry(diary, "2022-01-03", "Went on a fun date with my significant other and had a great time!");

    // Print the diary entries
    print_diary(diary, num_entries);

    return 0;
}