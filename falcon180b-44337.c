//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

struct entry {
    char date[20];
    char time[10];
    char content[MAX_ENTRY_LENGTH];
};

int num_entries = 0;
struct entry diary[MAX_ENTRIES];

void add_entry() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(diary[num_entries].date, sizeof(diary[num_entries].date), "%Y-%m-%d", t);
    strftime(diary[num_entries].time, sizeof(diary[num_entries].time), "%H:%M:%S", t);

    printf("Enter your entry:\n");
    fgets(diary[num_entries].content, MAX_ENTRY_LENGTH, stdin);

    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries yet.\n");
        return;
    }

    printf("Viewing entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].content);
    }
}

void search_entries() {
    char keyword[MAX_ENTRY_LENGTH];

    printf("Enter keyword to search:\n");
    fgets(keyword, MAX_ENTRY_LENGTH, stdin);

    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].content, keyword)!= NULL) {
            printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].content);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n");
    printf("Press 1 to add an entry.\n");
    printf("Press 2 to view entries.\n");
    printf("Press 3 to search entries.\n");
    printf("Press 4 to exit.\n");

    int choice = rand() % 4;

    switch (choice) {
        case 0:
            add_entry();
            break;
        case 1:
            view_entries();
            break;
        case 2:
            search_entries();
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}