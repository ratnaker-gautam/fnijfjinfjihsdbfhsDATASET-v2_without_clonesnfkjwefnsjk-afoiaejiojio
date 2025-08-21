//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char title[100];
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* title, char* content) {
    entries[num_entries].title[0] = '\0';
    entries[num_entries].content[0] = '\0';
    strcpy(entries[num_entries].title, title);
    strcpy(entries[num_entries].content, content);
    time(&entries[num_entries].timestamp);
    num_entries++;
}

void view_entry(int index) {
    printf("Title: %s\n", entries[index].title);
    printf("Content:\n%s\n", entries[index].content);
    printf("Timestamp: %s\n", ctime(&entries[index].timestamp));
}

void search_entries(char* keyword) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strstr(entries[i].content, keyword)!= NULL) {
            view_entry(i);
        }
    }
}

int main() {
    char choice;
    do {
        printf("Digital Diary\n");
        printf("A - Add Entry\n");
        printf("V - View Entry\n");
        printf("S - Search Entries\n");
        printf("Q - Quit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case 'A':
                char title[100], content[MAX_ENTRY_LENGTH];
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content: ");
                fgets(content, MAX_ENTRY_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0';
                add_entry(title, content);
                break;
            case 'V':
                int index;
                printf("Enter entry index: ");
                scanf("%d", &index);
                if (index >= 0 && index < num_entries) {
                    view_entry(index);
                } else {
                    printf("Invalid index.\n");
                }
                break;
            case 'S':
                char keyword[100];
                printf("Enter keyword: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case 'Q':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 'Q');

    return 0;
}