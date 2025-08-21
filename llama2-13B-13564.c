//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 500
#define ENTRY_SIZE 100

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

int main(void) {
    // Initialize diary array
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }

    // Read diary entries
    read_diary();

    // Add a new entry
    char today[20];
    get_date(today);
    char entry[ENTRY_SIZE];
    printf("What's your entry for today? ");
    fgets(entry, ENTRY_SIZE, stdin);
    write_diary(today, entry);

    // Print the current diary entries
    printf("Current Diary Entries:\n");
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }

    return 0;
}

// Function to read diary entries
void read_diary(void) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%d: %s\n", i + 1, diary[i].entry);
    }
}

// Function to write diary entries
void write_diary(char *date, char *entry) {
    int i = 0;
    for (; i < DIARY_SIZE; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            break;
        }
    }
    if (i == DIARY_SIZE) {
        printf("No such date found. Adding a new entry...\n");
        strcpy(diary[i].date, date);
        strcpy(diary[i].entry, entry);
    }
}

// Function to get current date
void get_date(char *date) {
    time_t now;
    time(&now);
    strftime(date, 20, "%Y-%m-%d", localtime(&now));
}