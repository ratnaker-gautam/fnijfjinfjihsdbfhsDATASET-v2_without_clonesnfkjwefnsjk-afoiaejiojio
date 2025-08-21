//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 50
#define MAX_INDEX_LEN 100

typedef struct {
    char entry[MAX_ENTRY_LEN];
    int index[MAX_INDEX_LEN];
} Entry;

Entry db[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* entry, int index_len, char* index) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Database full.\n");
        return;
    }

    int i;
    for (i = 0; i < index_len && i < MAX_INDEX_LEN; i++) {
        if (!isalpha(index[i])) {
            printf("Error: Invalid index.\n");
            return;
        }
    }

    strcpy(db[num_entries].entry, entry);
    int j = 0;
    while (index[j]!= '\0') {
        db[num_entries].index[j] = tolower(index[j]) - 'a';
        j++;
    }
    db[num_entries].index[j] = '\0';
    num_entries++;
}

void search_entry(char* keyword, int index_len, char* index) {
    int i;
    for (i = 0; i < num_entries; i++) {
        int j = 0;
        while (index[j]!= '\0' && j < MAX_INDEX_LEN) {
            if (tolower(index[j])!= db[i].index[j]) {
                break;
            }
            j++;
        }
        if (index[j] == '\0' && j > 0) {
            printf("Entry %d:\n%s\n", i+1, db[i].entry);
        }
    }
}

int main() {
    int choice;
    while (1) {
        printf("1. Add entry\n2. Search entry\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char entry[MAX_ENTRY_LEN];
                char index[MAX_INDEX_LEN];
                printf("Enter entry: ");
                scanf("%s", entry);
                printf("Enter index: ");
                scanf("%s", index);
                add_entry(entry, strlen(index), index);
                break;
            case 2:
                char keyword[MAX_ENTRY_LEN];
                printf("Enter keyword: ");
                scanf("%s", keyword);
                search_entry(keyword, 0, "");
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}