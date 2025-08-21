//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

struct entry {
    char date[20];
    char time[20];
    char content[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* diary, int num_entries, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* timeinfo = localtime(&now);
    strftime(diary[num_entries].date, 20, "%Y-%m-%d", timeinfo);
    strftime(diary[num_entries].time, 20, "%H:%M:%S", timeinfo);

    strncpy(diary[num_entries].content, content, MAX_ENTRY_LENGTH);
    diary[num_entries].content[MAX_ENTRY_LENGTH - 1] = '\0';

    num_entries++;
}

void view_entries(struct entry* diary, int num_entries) {
    printf("Diary Entries:\n");
    printf("--------------------\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s %s %s\n", diary[i].date, diary[i].time, diary[i].content);
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("Digital Diary\n");
        printf("--------------\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char content[MAX_ENTRY_LENGTH];
            printf("Enter your diary entry (max %d characters):\n", MAX_ENTRY_LENGTH - 1);
            fgets(content, MAX_ENTRY_LENGTH, stdin);

            add_entry(diary, num_entries, content);
            break;

        case 2:
            view_entries(diary, num_entries);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}