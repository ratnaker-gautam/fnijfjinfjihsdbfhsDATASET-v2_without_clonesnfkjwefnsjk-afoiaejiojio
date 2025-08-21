//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* new_entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }
    time_t now = time(NULL);
    strcpy(entries[num_entries].entry, new_entry);
    entries[num_entries].timestamp = now;
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s (%ld)\n", entries[i].entry, entries[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to your digital diary!\n");
    printf("Press enter to add an entry.\n");

    char entry[MAX_ENTRY_LENGTH];

    while (1) {
        fgets(entry, MAX_ENTRY_LENGTH, stdin);
        entry[strcspn(entry, "\n")] = '\0';
        if (entry[0] == '\0') {
            printf("Exiting...\n");
            break;
        }
        add_entry(entry);
    }

    printf("Your entries:\n");
    print_entries();

    return 0;
}