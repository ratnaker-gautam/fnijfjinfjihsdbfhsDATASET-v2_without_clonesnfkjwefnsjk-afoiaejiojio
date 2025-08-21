//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000
#define ENTRY_DELIMITER " "

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

void add_entry(Entry entries[], int num_entries, const char* input) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    Entry new_entry;
    strncpy(new_entry.entry, input, MAX_ENTRY_LENGTH - 1);
    new_entry.entry[MAX_ENTRY_LENGTH - 1] = '\0';
    new_entry.timestamp = time(NULL);

    entries[num_entries] = new_entry;
    num_entries++;
}

void display_entries(Entry entries[], int num_entries) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d: %s\n", i + 1, entries[i].entry);
        printf("Timestamp: %s\n\n", ctime(&entries[i].timestamp));
    }
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    printf("Welcome to the Digital Diary!\n");
    printf("Please enter your thoughts and feelings.\n");
    printf("Press ENTER to save your entry.\n");

    char input[MAX_ENTRY_LENGTH];
    while (1) {
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        add_entry(entries, num_entries, input);

        char* token = strtok(input, ENTRY_DELIMITER);
        while (token!= NULL) {
            if (isalpha(token[0])) {
                printf("Your entry contains the word '%s'.\n", token);
            }
            token = strtok(NULL, ENTRY_DELIMITER);
        }

        printf("Press ENTER to continue or type 'display' to view your entries.\n");
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        if (strcmp(input, "display") == 0) {
            display_entries(entries, num_entries);
        }
    }

    return 0;
}