//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIARY_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

struct diary_entry {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
};

void add_entry(struct diary_entry *diary, char *date, char *entry) {
    int i = 0;
    while (i < MAX_DIARY_ENTRIES && diary[i].date[0]!= '\0') {
        i++;
    }
    if (i == MAX_DIARY_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);
}

void read_entry(struct diary_entry *diary, char *date) {
    int i = 0;
    while (i < MAX_DIARY_ENTRIES && diary[i].date[0]!= '\0') {
        if (strcmp(diary[i].date, date) == 0) {
            printf("Entry for %s:\n%s\n", date, diary[i].entry);
            return;
        }
        i++;
    }
    printf("No entry found for %s.\n", date);
}

int main() {
    struct diary_entry diary[MAX_DIARY_ENTRIES];
    memset(diary, 0, sizeof(diary));

    char choice;
    do {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. Read entry\n");
        printf("3. Exit\n");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char date[20], entry[MAX_ENTRY_LENGTH];
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter entry:\n");
                fgets(entry, MAX_ENTRY_LENGTH, stdin);
                entry[strcspn(entry, "\n")] = '\0';
                add_entry(diary, date, entry);
                break;
            case '2':
                printf("Enter date to read entry: ");
                scanf("%s", date);
                read_entry(diary, date);
                break;
            case '3':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice!= '3');

    return 0;
}