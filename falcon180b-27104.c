//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

struct entry {
    char date[20];
    char time[20];
    char content[MAX_ENTRY_LENGTH];
};

int num_entries = 0;
struct entry diary[MAX_ENTRIES];

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", diary[num_entries].date);

    printf("Enter time (HH:MM:SS): ");
    scanf("%s", diary[num_entries].time);

    printf("Enter content:\n");
    char content[MAX_ENTRY_LENGTH];
    fgets(content, MAX_ENTRY_LENGTH, stdin);
    strcpy(diary[num_entries].content, content);

    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("Diary is empty!\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("%s %s:\n%s\n\n", diary[i].date, diary[i].time, diary[i].content);
    }
}

void search_entries(char *keyword) {
    if (num_entries == 0) {
        printf("Diary is empty!\n");
        return;
    }

    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].content, keyword)!= NULL) {
            printf("%s %s:\n%s\n\n", diary[i].date, diary[i].time, diary[i].content);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to your digital diary!\n\n");

    while (1) {
        printf("\nOptions:\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry();
                break;
            case 2:
                view_entries();
                break;
            case 3:
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case 4:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid option!\n");
        }
    }

    return 0;
}