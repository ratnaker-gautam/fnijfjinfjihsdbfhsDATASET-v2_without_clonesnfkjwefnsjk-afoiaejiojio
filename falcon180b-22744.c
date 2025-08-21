//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char time[20];
    char entry[ENTRY_LENGTH];
} Entry;

Entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(diary[num_entries].date, 20, "%m/%d/%Y", t);
    strftime(diary[num_entries].time, 20, "%I:%M %p", t);

    printf("Enter your entry:\n");
    fgets(diary[num_entries].entry, ENTRY_LENGTH, stdin);

    num_entries++;
}

void view_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].entry);
    }
}

void search_entries(char *keyword) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strstr(diary[i].entry, keyword)) {
            printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    int choice;
    do {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry();
                break;
            case 2:
                view_entries();
                break;
            case 3:
                char keyword[ENTRY_LENGTH];
                printf("Enter keyword to search: ");
                fgets(keyword, ENTRY_LENGTH, stdin);
                search_entries(keyword);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}