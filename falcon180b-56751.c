//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[16];
    char text[MAX_ENTRY_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: diary is full.\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].text, text);

    num_entries++;
}

void display_entries() {
    printf("Digital Diary:\n");
    printf("-----------------\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].text);
    }
}

int main() {
    char buffer[MAX_ENTRY_LENGTH];
    char date[16];
    time_t now = time(NULL);

    strftime(date, sizeof(date), "%Y-%m-%d", localtime(&now));

    while (1) {
        printf("Enter a diary entry (blank to exit):\n");
        fgets(buffer, MAX_ENTRY_LENGTH, stdin);

        if (feof(stdin)) {
            printf("Exiting...\n");
            break;
        }

        if (strlen(buffer) == 0) {
            continue;
        }

        add_entry(date, buffer);
    }

    display_entries();

    return 0;
}