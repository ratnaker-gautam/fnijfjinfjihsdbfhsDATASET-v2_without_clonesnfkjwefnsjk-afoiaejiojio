//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DIARY_SIZE 100
#define MAX_ENTRIES 10

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[100];
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[MAX_ENTRIES];

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i;

    // Find the first available slot in the array
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (diary[i].date[0] == '\0') {
            break;
        }
    }

    // If no available slots, wrap around to the beginning of the array
    if (i == MAX_ENTRIES) {
        i = 0;
    }

    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
}

// Function to print all diary entries
void print_diary() {
    int i;

    printf("Diary Entries:\n");
    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("[%s] %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    srand(time(NULL));

    // Initialize the diary array with random entries
    for (int i = 0; i < MAX_ENTRIES; i++) {
        char date[20];
        char entry[100];

        // Generate a random date and entry
        sprintf(date, "%d-%d-%d", rand() % 100, rand() % 31, rand() % 24);
        sprintf(entry, "I did something random today... %d", rand() % 1000);

        add_entry(date, entry);
    }

    // Print the diary entries
    print_diary();

    return 0;
}