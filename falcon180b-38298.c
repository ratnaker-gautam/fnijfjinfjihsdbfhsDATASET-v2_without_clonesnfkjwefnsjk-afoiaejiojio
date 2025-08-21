//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_SIZE 5000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_SIZE];
} Entry;

Entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }
    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].entry, entry);
    num_entries++;
}

void view_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s:\n%s\n\n", diary[i].date, diary[i].entry);
    }
}

void delete_entry(char* date) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(diary[i].date, date) == 0) {
            memmove(&diary[i], &diary[i+1], sizeof(Entry) * (num_entries - i - 1));
            num_entries--;
            break;
        }
    }
}

void search_entries(char* keyword) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strstr(diary[i].entry, keyword)!= NULL) {
            printf("%s:\n%s\n\n", diary[i].date, diary[i].entry);
        }
    }
}

int main() {
    char choice;
    while (1) {
        printf("Digital Diary\n");
        printf("1. Add entry\n2. View entries\n3. Delete entry\n4. Search entries\n5. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char date[20], entry[MAX_ENTRY_SIZE];
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter entry:\n");
                fgets(entry, MAX_ENTRY_SIZE, stdin);
                add_entry(date, entry);
                break;
            case '2':
                view_entries();
                break;
            case '3':
                char del_date[20];
                printf("Enter date to delete (YYYY-MM-DD): ");
                scanf("%s", del_date);
                delete_entry(del_date);
                break;
            case '4':
                char search_keyword[MAX_ENTRY_SIZE];
                printf("Enter keyword to search: ");
                scanf("%s", search_keyword);
                search_entries(search_keyword);
                break;
            case '5':
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}