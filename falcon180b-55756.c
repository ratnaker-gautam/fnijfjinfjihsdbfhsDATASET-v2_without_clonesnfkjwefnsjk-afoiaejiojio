//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1000

typedef struct {
    char text[MAX_ENTRY_LEN];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }
    strcpy(entries[num_entries].text, text);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
    printf("Entry added.\n");
}

void view_entries() {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }
    for (int i = 0; i < num_entries; i++) {
        printf("%s (%s)\n", entries[i].text, ctime(&entries[i].timestamp));
    }
}

void search_entries(char *keyword) {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].text, keyword)) {
            printf("%s (%s)\n", entries[i].text, ctime(&entries[i].timestamp));
        }
    }
}

int main() {
    char choice;
    while (1) {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char text[MAX_ENTRY_LEN];
                printf("Enter your entry: ");
                scanf("%s", text);
                add_entry(text);
                break;
            case '2':
                view_entries();
                break;
            case '3':
                char keyword[MAX_ENTRY_LEN];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case '4':
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}