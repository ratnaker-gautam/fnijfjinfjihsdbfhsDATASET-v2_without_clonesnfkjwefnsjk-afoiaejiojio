//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_BOXES 5
#define GRATITUDE_ENTRIES 5

typedef struct {
    char date[20];
    char entry[50];
    char feeling[20];
} gratitude_entry_t;

gratitude_entry_t entries[GRATITUDE_ENTRIES];

void init_gratitude() {
    int i;
    for (i = 0; i < GRATITUDE_ENTRIES; i++) {
        strcpy(entries[i].date, "");
        strcpy(entries[i].entry, "");
        strcpy(entries[i].feeling, "");
    }
}

void add_gratitude(char *date, char *entry, char *feeling) {
    int i;
    for (i = 0; i < GRATITUDE_ENTRIES; i++) {
        if (strcmp(date, entries[i].date) == 0) {
            strcpy(entries[i].entry, entry);
            strcpy(entries[i].feeling, feeling);
            break;
        }
    }
    if (i == GRATITUDE_ENTRIES) {
        printf("Error: No more space for gratitude entries!\n");
    }
}

void display_gratitude() {
    int i;
    for (i = 0; i < GRATITUDE_ENTRIES; i++) {
        printf("%s: %s (%s)\n", entries[i].date, entries[i].entry, entries[i].feeling);
    }
}

int main() {
    init_gratitude();

    char date[20];
    char entry[50];
    char feeling[20];

    do {
        printf("What are you grateful for today?\n");
        fgets(date, 20, stdin);
        fgets(entry, 50, stdin);
        fgets(feeling, 20, stdin);

        add_gratitude(date, entry, feeling);

    } while (1);

    display_gratitude();

    return 0;
}