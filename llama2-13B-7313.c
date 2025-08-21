//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 1000

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[100];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[DIARY_SIZE];

// Function to read and write diary entries
void read_diary(void);
void write_diary(const char* date, const char* entry);

// Function to display diary entries
void display_diary(void);

int main(void) {
    // Initialize diary array
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }

    // Read diary entries until user quits
    while (1) {
        read_diary();

        // Display diary entries
        display_diary();

        // Ask user if they want to continue
        printf("Do you want to continue writing in your diary? (y/n): ");
        char cont = getchar();

        if (cont == 'n') {
            break;
        }
    }

    return 0;
}

// Function to read and write diary entries
void read_diary(void) {
    // Print prompt to user
    printf("Enter date (mm/dd/yyyy): ");

    // Get date from user
    char date[20];
    fgets(date, 20, stdin);

    // Print prompt to user
    printf("Enter entry: ");

    // Get entry from user
    char entry[100];
    fgets(entry, 100, stdin);

    // Store entry in diary array
    for (int i = 0; i < DIARY_SIZE; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            strcpy(diary[i].entry, entry);
            break;
        }
    }
}

// Function to display diary entries
void display_diary(void) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        printf("%s (%s)\n", diary[i].date, diary[i].entry);
    }
}