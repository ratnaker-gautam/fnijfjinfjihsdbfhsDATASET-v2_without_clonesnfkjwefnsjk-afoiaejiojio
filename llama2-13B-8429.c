//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: irregular
// Digital Diary of a Crazy Cat Lady

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 255

typedef struct {
    char name[MAX_NAME_LEN];
    char desc[MAX_DESC_LEN];
    time_t date;
} entry_t;

entry_t entries[MAX_ENTRIES];
int curr_entry = 0;

void add_entry(char *name, char *desc) {
    if (curr_entry == MAX_ENTRIES) {
        printf("Sorry, the digital diary is full! 😿\n");
        return;
    }

    strcpy(entries[curr_entry].name, name);
    strcpy(entries[curr_entry].desc, desc);
    entries[curr_entry].date = time(NULL);
    curr_entry++;
}

void view_entries() {
    printf("Digital Diary of a Crazy Cat Lady\n");
    for (int i = 0; i < curr_entry; i++) {
        printf("Entry %d: %s - %s (%s)\n", i + 1, entries[i].name, entries[i].desc, ctime(&entries[i].date));
    }
    printf("There are %d entries in the digital diary. 😺\n", curr_entry);
}

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);

    while (1) {
        printf("🐱 Welcome to the digital diary of a crazy cat lady! 🐱\n");
        printf("Enter a name for the new entry: ");
        char name[MAX_NAME_LEN];
        fgets(name, MAX_NAME_LEN, stdin);
        printf("Enter a description for the new entry: ");
        char desc[MAX_DESC_LEN];
        fgets(desc, MAX_DESC_LEN, stdin);
        add_entry(name, desc);
        view_entries();
    }

    return 0;
}