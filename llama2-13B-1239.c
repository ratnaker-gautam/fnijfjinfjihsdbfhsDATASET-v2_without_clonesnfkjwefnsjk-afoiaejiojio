//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 256

// Define a struct to store diary entries
struct diary_entry {
    char date[20];
    char entry[ENTRY_SIZE];
};

// Define a array to store diary entries
struct diary_entry diary[DIARY_SIZE];

// Function to print the diary entries
void print_diary() {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        printf("%s\n", diary[i].entry);
    }
}

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            break;
        }
    }
    if (i == DIARY_SIZE) {
        printf("Error: Diary full! Please delete some entries before adding more.\n");
    }
}

// Function to delete a diary entry
void delete_entry(char *date) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            memset(diary[i].entry, 0, ENTRY_SIZE);
            break;
        }
    }
}

// Function to search for a diary entry
int search_entry(char *date) {
    int i;
    for (i = 0; i < DIARY_SIZE; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    char date[20];
    char entry[ENTRY_SIZE];

    // Print the diary entries
    print_diary();

    // Add a new diary entry
    printf("Add a new diary entry: ");
    fgets(entry, ENTRY_SIZE, stdin);
    add_entry(date, entry);

    // Delete a diary entry
    printf("Delete a diary entry: ");
    fgets(date, 20, stdin);
    delete_entry(date);

    // Search for a diary entry
    printf("Search for a diary entry: ");
    fgets(date, 20, stdin);
    int index = search_entry(date);
    if (index != -1) {
        printf("Found entry on %s\n", diary[index].date);
    } else {
        printf("No entry found\n");
    }

    return 0;
}