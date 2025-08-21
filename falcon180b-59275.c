//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char text[MAX_ENTRY_LENGTH];
    time_t timestamp;
} entry_t;

entry_t entries[MAX_ENTRIES];
int entry_count = 0;

void add_entry(char *text) {
    if (entry_count >= MAX_ENTRIES) {
        printf("Maximum number of entries reached.\n");
        return;
    }

    entry_t new_entry = {
       .text = strdup(text),
       .timestamp = time(NULL)
    };

    memcpy(&entries[entry_count], &new_entry, sizeof(entry_t));
    entry_count++;
}

void delete_entry(int index) {
    if (index < 0 || index >= entry_count) {
        printf("Invalid entry index.\n");
        return;
    }

    free(entries[index].text);

    for (int i = index; i < entry_count - 1; i++) {
        memcpy(&entries[i], &entries[i + 1], sizeof(entry_t));
    }

    entry_count--;
}

void print_entries() {
    for (int i = 0; i < entry_count; i++) {
        printf("%s - %s\n", ctime(&entries[i].timestamp), entries[i].text);
    }
}

int main() {
    add_entry("First entry");
    add_entry("Second entry");
    print_entries();

    delete_entry(0);
    print_entries();

    return 0;
}