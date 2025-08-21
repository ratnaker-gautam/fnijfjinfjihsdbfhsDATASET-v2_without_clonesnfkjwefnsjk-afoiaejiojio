//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n%s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    char input[100];
    char date[20];
    char entry[MAX_ENTRY_LENGTH];

    time_t now = time(NULL);
    strftime(date, 20, "%Y-%m-%d", localtime(&now));

    while (1) {
        printf("Enter a diary entry (type 'quit' to exit):\n");
        fgets(input, 100, stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        int len = strlen(input);
        if (len > MAX_ENTRY_LENGTH) {
            printf("Entry too long.\n");
            continue;
        }
        strcpy(entry, input);
        add_entry(date, entry);
    }

    print_entries();

    return 0;
}