//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[20];
    char entry[500];
} Entry;

Entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    if(num_entries >= MAX_ENTRIES) {
        printf("Diary is full, cannot add more entries.\n");
        return;
    }

    Entry new_entry;
    time_t now = time(NULL);
    strftime(new_entry.date, 20, "%Y-%m-%d", localtime(&now));

    printf("Enter your diary entry:\n");
    fgets(new_entry.entry, 500, stdin);

    diary[num_entries] = new_entry;
    num_entries++;

    printf("Entry added successfully.\n");
}

void view_entries() {
    if(num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Diary entries:\n");
    for(int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

void search_entries(char* keyword) {
    if(num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Search results:\n");
    for(int i = 0; i < num_entries; i++) {
        if(strstr(diary[i].entry, keyword)!= NULL) {
            printf("%s - %s\n", diary[i].date, diary[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n");

    while(1) {
        int choice;
        printf("\nChoose an option:\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                add_entry();
                break;
            case 2:
                view_entries();
                break;
            case 3:
                char keyword[100];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}