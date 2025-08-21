//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char content[MAX_ENTRY_LENGTH];
};

int num_entries = 0;
struct entry diary[MAX_ENTRIES];

void add_entry(char *date, char *content) {
    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].content, content);
    num_entries++;
}

void view_entries() {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].content);
    }
}

void search_entries(char *keyword) {
    printf("Search Results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].content, keyword)) {
            printf("%s: %s\n", diary[i].date, diary[i].content);
        }
    }
}

void delete_entry(char *date) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            for (int j = i; j < num_entries - 1; j++) {
                strcpy(diary[j].date, diary[j + 1].date);
                strcpy(diary[j].content, diary[j + 1].content);
            }
            num_entries--;
            break;
        }
    }
}

int main() {
    char choice;
    do {
        system("clear");
        printf("Digital Diary\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Search Entries\n");
        printf("4. Delete Entry\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char date[20];
                char content[MAX_ENTRY_LENGTH];
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter content:\n");
                fgets(content, MAX_ENTRY_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // remove newline character
                add_entry(date, content);
                break;
            case '2':
                view_entries();
                break;
            case '3':
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword to search: ");
                fgets(keyword, MAX_ENTRY_LENGTH, stdin);
                keyword[strcspn(keyword, "\n")] = '\0'; // remove newline character
                search_entries(keyword);
                break;
            case '4':
                char del_date[20];
                printf("Enter date to delete (YYYY-MM-DD): ");
                scanf("%s", del_date);
                delete_entry(del_date);
                break;
            case '5':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= '5');

    return 0;
}