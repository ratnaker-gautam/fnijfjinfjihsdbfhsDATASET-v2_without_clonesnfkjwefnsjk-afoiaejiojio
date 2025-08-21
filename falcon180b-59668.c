//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void write_entry(char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Diary is full.\n");
        return;
    }

    time_t now = time(NULL);
    strcpy(entries[num_entries].text, text);
    entries[num_entries].timestamp = now;
    num_entries++;
}

void print_entries() {
    if (num_entries == 0) {
        printf("The diary is empty.\n");
        return;
    }

    printf("Diary entries:\n");
    for (int i = 0; i < num_entries; i++) {
        char* date_str = ctime(&entries[i].timestamp);
        printf("%s - %s\n", date_str, entries[i].text);
    }
}

void main() {
    setbuf(stdout, NULL);
    setbuf(stdin, NULL);

    printf("Welcome to the Digital Diary!\n");

    while (1) {
        printf("Enter your thoughts: ");
        char input[MAX_ENTRY_LENGTH];
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // remove newline character

        if (strlen(input) == 0) {
            printf("Empty input. Try again.\n");
            continue;
        }

        write_entry(input);
        printf("Entry saved.\n");
    }
}