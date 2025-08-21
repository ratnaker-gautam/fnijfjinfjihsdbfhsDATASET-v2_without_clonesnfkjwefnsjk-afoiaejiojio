//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 255

typedef struct {
    char title[MAX_LENGTH];
    char content[MAX_LENGTH];
    time_t date;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *title, char *content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Digital diary is full. Sorry, cannot add any more entries.\n");
        return;
    }

    strcpy(entries[num_entries].title, title);
    strcpy(entries[num_entries].content, content);
    entries[num_entries].date = time(NULL);
    num_entries++;
}

void view_entries() {
    int i;

    printf("Digital Diary\n");
    for (i = 0; i < num_entries; i++) {
        printf("%d. %s - %s\n", i + 1, entries[i].title, entries[i].content);
    }
}

int main() {
    char title[MAX_LENGTH];
    char content[MAX_LENGTH];

    while (1) {
        printf("Enter a title: ");
        fgets(title, MAX_LENGTH, stdin);
        printf("Enter some content: ");
        fgets(content, MAX_LENGTH, stdin);

        add_entry(title, content);

        view_entries();
    }

    return 0;
}