//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[11];
    char time[9];
    char entry[200];
} Entry;

Entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(diary[num_entries].date, sizeof(diary[num_entries].date), "%Y-%m-%d", t);
    strftime(diary[num_entries].time, sizeof(diary[num_entries].time), "%H:%M:%S", t);
    printf("Enter your diary entry:\n");
    fgets(diary[num_entries].entry, sizeof(diary[num_entries].entry), stdin);
    num_entries++;
}

void view_entries() {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].entry);
    }
}

void search_entries(char *keyword) {
    int matches = 0;
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].entry, keyword)) {
            printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].entry);
            matches++;
        }
    }
    if (matches == 0) {
        printf("No matches found.\n");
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
                char keyword[50];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);
    return 0;
}