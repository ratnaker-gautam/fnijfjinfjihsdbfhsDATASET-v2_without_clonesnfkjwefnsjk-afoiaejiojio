//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} entry_t;

entry_t diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(diary[num_entries].date, sizeof(diary[num_entries].date), "%Y-%m-%d %H:%M:%S", t);
    strncpy(diary[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    srand(time(NULL));

    add_entry("First entry!");
    add_entry("Second entry!");
    add_entry("Third entry!");

    view_entries();

    return 0;
}