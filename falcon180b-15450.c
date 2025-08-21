//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRY_LENGTH 2048
#define MAX_ENTRIES 1000

typedef struct {
    char text[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(entries[num_entries].text, text, MAX_ENTRY_LENGTH - 1);
    entries[num_entries].text[MAX_ENTRY_LENGTH - 1] = '\0';
    entries[num_entries].timestamp = now;

    num_entries++;
}

void print_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("%s (%s)\n", entries[i].text, ctime(&entries[i].timestamp));
    }
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    char input[MAX_ENTRY_LENGTH];
    while (fgets(input, MAX_ENTRY_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0) {
            continue;
        }

        add_entry(input);
    }

    print_entries();

    return 0;
}