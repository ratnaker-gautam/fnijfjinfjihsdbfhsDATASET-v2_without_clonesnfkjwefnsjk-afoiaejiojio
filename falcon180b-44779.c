//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* new_entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }

    strncpy(diary[num_entries].entry, new_entry, MAX_ENTRY_LENGTH);
    time(&diary[num_entries].timestamp);
    num_entries++;

    printf("Entry added: %s\n", new_entry);
}

void view_entries() {
    if (num_entries == 0) {
        printf("Diary is empty. No entries to view.\n");
        return;
    }

    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&diary[i].timestamp), diary[i].entry);
    }
}

void delete_entry(int index) {
    if (index >= num_entries || index < 0) {
        printf("Invalid entry index.\n");
        return;
    }

    for (int i = index; i < num_entries - 1; i++) {
        strncpy(diary[i].entry, diary[i + 1].entry, MAX_ENTRY_LENGTH);
        diary[i].timestamp = diary[i + 1].timestamp;
    }

    num_entries--;

    printf("Entry deleted: %s\n", diary[index].entry);
}

int main() {
    srand(time(NULL));

    add_entry("First entry");
    add_entry("Second entry");

    view_entries();

    delete_entry(1);

    view_entries();

    return 0;
}