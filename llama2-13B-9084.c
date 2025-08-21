//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

typedef struct {
    char date[30];
    char entry[ENTRY_SIZE];
} entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void add_entry(char *date, char *entry) {
    if (curr_entry == MAX_ENTRIES) {
        printf("Digital Diary is full, please delete some entries before adding new ones.\n");
        return;
    }

    strcpy(entries[curr_entry].date, date);
    strcpy(entries[curr_entry].entry, entry);
    curr_entry++;
}

void display_entries() {
    printf("--- Digital Diary ---\n");
    for (int i = 0; i < curr_entry; i++) {
        printf("[%s] %s\n", entries[i].date, entries[i].entry);
    }
    printf("\n");
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    while (1) {
        printf("Add Entry: ");
        char date[30];
        char entry[ENTRY_SIZE];
        fgets(date, 30, stdin);
        fgets(entry, ENTRY_SIZE, stdin);

        add_entry(date, entry);

        display_entries();

        printf("Continue (y/n)? ");
        char cont = getchar();

        if (cont == 'n') {
            break;
        }
    }

    return 0;
}