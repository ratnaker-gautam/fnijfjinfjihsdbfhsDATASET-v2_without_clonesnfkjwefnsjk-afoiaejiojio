//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char date[20];
    char entry[MAX_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void init_diary() {
    int i;
    for (i = 0; i < MAX_ENTRIES; i++) {
        entries[i].date[0] = '\0';
        entries[i].entry[0] = '\0';
    }
}

void add_entry(char *date, char *entry) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(date, entries[i].date) > 0) {
            break;
        }
    }
    if (i == num_entries) {
        printf("Error: No more space in diary!\n");
        return;
    }
    strcpy(entries[i].date, date);
    strcpy(entries[i].entry, entry);
    num_entries++;
}

void display_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    init_diary();

    char date[20];
    char entry[MAX_LENGTH];

    printf("Welcome to my digital diary!\n");

    while (1) {
        printf("Enter date (mm/dd/yyyy): ");
        fgets(date, 20, stdin);
        add_entry(date, entry);

        printf("Enter entry: ");
        fgets(entry, MAX_LENGTH, stdin);

        display_entries();

        printf("Do you want to add another entry? (y/n): ");
        char answer;
        scanf(" %c", &answer);

        if (answer == 'n') {
            break;
        }
    }

    return 0;
}