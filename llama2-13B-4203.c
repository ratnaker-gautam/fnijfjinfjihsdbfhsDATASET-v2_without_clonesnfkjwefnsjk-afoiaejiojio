//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: dynamic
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

// Function to read and write diary entries
void read_diary(void);
void write_diary(char *date, char *entry);

// Function to print diary entries
void print_diary(void);

int main(void) {
    // Initialize diary array
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }

    // Read diary entries
    read_diary();

    // Print diary entries
    print_diary();

    return 0;
}

// Function to read diary entries
void read_diary(void) {
    // Loop through diary entries
    for (int i = 0; i < DIARY_SIZE; i++) {
        // Read date and entry from user
        printf("Enter date (mm/dd/yyyy): ");
        fgets(diary[i].date, 20, stdin);
        printf("Enter entry: ");
        fgets(diary[i].entry, ENTRY_SIZE, stdin);

        // Check for invalid input
        if (diary[i].date[0] == '\0' || diary[i].entry[0] == '\0') {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        // Add entry to diary array
        diary[i].date[strcspn(diary[i].date, "\n")] = '\0';
        diary[i].entry[strcspn(diary[i].entry, "\n")] = '\0';
    }
}

// Function to print diary entries
void print_diary(void) {
    // Loop through diary entries
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%s\n", diary[i].date);
        printf("%s\n", diary[i].entry);
    }
}