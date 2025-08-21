//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 500

typedef struct {
    char date[11];
    char entry[ENTRY_LENGTH];
} diary_entry;

diary_entry diary[MAX_ENTRIES];
int num_entries = 0;

void init() {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].entry, "");
    }
}

void display_menu() {
    printf("Digital Diary\n");
    printf("1. Write a new entry\n");
    printf("2. Read previous entries\n");
    printf("3. Exit\n");
}

void write_entry() {
    char date[11];
    time_t now = time(NULL);
    strftime(date, 11, "%Y-%m-%d", localtime(&now));

    printf("Enter your entry for %s:\n", date);
    fgets(diary[num_entries].entry, ENTRY_LENGTH, stdin);

    strcpy(diary[num_entries].date, date);
    num_entries++;

    printf("Entry saved!\n");
}

void read_entries() {
    if (num_entries == 0) {
        printf("No entries yet.\n");
        return;
    }

    printf("Previous entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    init();

    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                write_entry();
                break;
            case 2:
                read_entries();
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}