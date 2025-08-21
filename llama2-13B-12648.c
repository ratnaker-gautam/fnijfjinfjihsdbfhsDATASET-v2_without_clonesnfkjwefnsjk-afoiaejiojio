//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 200

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[DIARY_SIZE];

// Function to read and write diary entries
void read_diary(void);
void write_diary(const char* date, const char* entry);

// Function to print diary entries
void print_diary(void);

int main(void) {
    // Initialize diary
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }

    // Read diary entries until user presses 'q'
    while (1) {
        char choice;
        printf("Enter a command (q to quit): ");
        scanf(" %c", &choice);

        if (choice == 'q') {
            break;
        }

        // Read diary entry
        read_diary();

        // Write diary entry
        write_diary(get_date(), get_entry());
    }

    // Print diary entries
    print_diary();

    return 0;
}

// Function to read diary entries
void read_diary(void) {
    int index = 0;
    char date[20];
    char entry[ENTRY_SIZE];

    printf("Select a diary entry (1-%d): ", DIARY_SIZE);
    scanf("%d", &index);

    if (index < 0 || index >= DIARY_SIZE) {
        printf("Invalid entry selection\n");
        return;
    }

    strcpy(date, diary[index].date);
    strcpy(entry, diary[index].entry);

    printf("Diary entry for %s: %s\n", date, entry);
}

// Function to write diary entries
void write_diary(const char* date, const char* entry) {
    int index = 0;

    // Find the next available slot in the diary
    for (int i = 0; i < DIARY_SIZE; i++) {
        if (diary[i].date[0] == '\0') {
            index = i;
            break;
        }
    }

    if (index == DIARY_SIZE) {
        printf("Diary is full. Please delete old entries before adding new ones.\n");
        return;
    }

    strcpy(diary[index].date, date);
    strcpy(diary[index].entry, entry);

    printf("Diary entry added for %s: %s\n", date, entry);
}

// Function to print diary entries
void print_diary(void) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

// Utility functions
void get_date(char date[20]) {
    printf("Enter today's date (mm/dd/yy): ");
    scanf(" %19s", date);
}

void get_entry(char entry[ENTRY_SIZE]) {
    printf("Enter today's entry: ");
    scanf(" %19s", entry);
}