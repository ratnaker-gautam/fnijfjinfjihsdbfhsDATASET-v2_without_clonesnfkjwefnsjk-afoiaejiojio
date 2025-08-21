//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: automated
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} entry_t;

entry_t diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].entry, entry);
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

void delete_entry(int index) {
    for (int i = index; i < num_entries - 1; i++) {
        strcpy(diary[i].date, diary[i+1].date);
        strcpy(diary[i].entry, diary[i+1].entry);
    }
    num_entries--;
}

void search_entry(char* keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].entry, keyword)) {
            printf("%s - %s\n", diary[i].date, diary[i].entry);
        }
    }
}

int main() {
    char choice;
    do {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. Print entries\n");
        printf("3. Delete entry\n");
        printf("4. Search entry\n");
        printf("5. Exit\n");
        scanf("%c", &choice);

        switch(choice) {
            case '1':
                char date[20];
                printf("Enter date (dd/mm/yyyy): ");
                scanf("%s", date);
                char entry[MAX_ENTRY_LENGTH];
                printf("Enter entry:\n");
                gets(entry);
                add_entry(date, entry);
                break;
            case '2':
                print_entries();
                break;
            case '3':
                printf("Enter index of entry to delete: ");
                int index;
                scanf("%d", &index);
                delete_entry(index);
                break;
            case '4':
                char keyword[100];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entry(keyword);
                break;
            case '5':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= '5');

    return 0;
}