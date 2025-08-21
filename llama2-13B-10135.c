//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 256

// Structure to hold diary entries
typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

// Array to hold diary entries
diary_entry_t diary[DIARY_SIZE];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i = 0;
    for (; i < DIARY_SIZE; i++) {
        if (strcmp(diary[i].date, date) == 0) break;
    }
    if (i == DIARY_SIZE) {
        printf("Error: Diary full, cannot add new entry\n");
        return;
    }
    strcpy(diary[i].entry, entry);
}

// Function to display the diary
void display_diary() {
    int i = 0;
    for (; i < DIARY_SIZE; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

// Main function
int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    // Ask user for date and entry
    printf("Enter date (mm/dd/yy): ");
    char date[20];
    fgets(date, 20, stdin);
    printf("Enter entry: ");
    char entry[ENTRY_SIZE];
    fgets(entry, ENTRY_SIZE, stdin);

    // Add entry to diary
    add_entry(date, entry);

    // Display diary
    display_diary();

    return 0;
}