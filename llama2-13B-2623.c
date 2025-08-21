//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 10000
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
void write_diary(const char* date, const char* entry);

int main(void) {
    // Initialize diary array
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }

    // Read diary entries
    read_diary();

    // Print diary entries
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }

    return 0;
}

// Function to read diary entries
void read_diary(void) {
    // Open diary file
    FILE* diary_file = fopen("diary.txt", "r");

    // Check if file opened successfully
    if (diary_file == NULL) {
        printf("Error: Unable to open diary file\n");
        return;
    }

    // Read diary entries from file
    for (int i = 0; i < DIARY_SIZE; i++) {
        fgets(diary[i].date, 20, diary_file);
        fgets(diary[i].entry, ENTRY_SIZE, diary_file);
    }

    // Close diary file
    fclose(diary_file);
}

// Function to write diary entries
void write_diary(const char* date, const char* entry) {
    // Open diary file
    FILE* diary_file = fopen("diary.txt", "a");

    // Check if file opened successfully
    if (diary_file == NULL) {
        printf("Error: Unable to open diary file\n");
        return;
    }

    // Write diary entry to file
    fprintf(diary_file, "%s: %s\n", date, entry);

    // Close diary file
    fclose(diary_file);
}