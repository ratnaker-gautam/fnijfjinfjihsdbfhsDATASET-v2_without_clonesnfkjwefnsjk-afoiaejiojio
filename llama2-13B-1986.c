//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 255

typedef struct {
    char date[20];
    char entry[MAX_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void add_entry(char *date, char *entry) {
    if (curr_entry == MAX_ENTRIES) {
        printf("Digital Diary is full, cannot add more entries!\n");
        return;
    }

    strcpy(entries[curr_entry].date, date);
    strcpy(entries[curr_entry].entry, entry);
    curr_entry++;
}

void view_entry(int index) {
    if (index < 0 || index >= curr_entry) {
        printf("Invalid entry index\n");
        return;
    }

    printf("Date: %s\n", entries[index].date);
    printf("Entry: %s\n", entries[index].entry);
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    while (1) {
        printf("Digital Diary>\ ");
        char date[20];
        char entry[MAX_LENGTH];

        fgets(date, 20, stdin);
        fgets(entry, MAX_LENGTH, stdin);

        add_entry(date, entry);

        view_entry(0);
    }

    return 0;
}