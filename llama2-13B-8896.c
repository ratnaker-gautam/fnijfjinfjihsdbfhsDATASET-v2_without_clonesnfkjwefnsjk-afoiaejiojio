//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the diary struct
typedef struct {
    char *name;
    char *date;
    char *entry;
} diary_t;

// Define the diary array
diary_t diaries[10];

// Function to initialize the diary array
void init_diaries() {
    int i;
    for (i = 0; i < 10; i++) {
        diaries[i].name = "Unknown";
        diaries[i].date = "Unknown";
        diaries[i].entry = "Unknown";
    }
}

// Function to add a new diary entry
void add_entry(char *name, char *date, char *entry) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(diaries[i].name, name) == 0) {
            break;
        }
    }
    if (i == 10) {
        printf("Error: Diary is full, cannot add new entry\n");
        return;
    }
    diaries[i].name = name;
    diaries[i].date = date;
    diaries[i].entry = entry;
}

// Function to print all diary entries
void print_diaries() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%s - %s - %s\n", diaries[i].name, diaries[i].date, diaries[i].entry);
    }
}

int main() {
    init_diaries();

    // Add some diary entries
    add_entry("Alice", "March 10", "Went to the park");
    add_entry("Bob", "March 12", "Went to the store");
    add_entry("Charlie", "March 15", "Went to the beach");

    // Print all diary entries
    print_diaries();

    return 0;
}