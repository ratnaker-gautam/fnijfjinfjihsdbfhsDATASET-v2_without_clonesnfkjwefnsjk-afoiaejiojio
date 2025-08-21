//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

struct Entry {
    char title[50];
    char content[1000];
};

struct Entry entries[MAX_ENTRIES];
int numEntries = 0;

int main() {
    int i, choice;
    char input[100];

    printf("Welcome to your C Digital Diary!\n");

    do {
        printf("\nEnter your choice: 1. Add Entry 2. List Entries 3. Search Entries 4. Delete Entry 5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter entry title: ");
                scanf("%s", input);
                printf("Enter entry content: ");
                scanf("%s", input);
                strcpy(entries[numEntries].title, input);
                strcpy(entries[numEntries].content, input);
                numEntries++;
                printf("Entry added successfully!\n");
                break;
            case 2:
                printf("\nList of Entries:\n");
                for (i = 0; i < numEntries; i++) {
                    printf("Title: %s\nContent: %s\n", entries[i].title, entries[i].content);
                }
                break;
            case 3:
                printf("Enter search keyword: ");
                scanf("%s", input);
                for (i = 0; i < numEntries; i++) {
                    if (strcmp(entries[i].title, input) == 0 || strcmp(entries[i].content, input) == 0) {
                        printf("Title: %s\nContent: %s\n", entries[i].title, entries[i].content);
                    }
                }
                break;
            case 4:
                printf("Enter entry number to delete: ");
                scanf("%d", &i);
                if (i >= 0 && i < numEntries) {
                    strcpy(entries[i].title, "");
                    strcpy(entries[i].content, "");
                    numEntries--;
                }
                break;
            case 5:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 5);

    return 0;
}