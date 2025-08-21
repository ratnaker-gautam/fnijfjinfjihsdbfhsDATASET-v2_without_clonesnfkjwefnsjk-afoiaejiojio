//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *date, char *entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void display_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s:\n%s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    char choice;
    while (1) {
        printf("Digital Diary\n");
        printf("1. Add entry\n2. Display entries\n3. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char date[20];
                char entry[MAX_ENTRY_LENGTH];
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter entry:\n");
                scanf("%[^\n]", entry);
                add_entry(date, entry);
                break;
            case '2':
                display_entries();
                break;
            case '3':
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}