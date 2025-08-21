//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char time[20];
    char content[MAX_ENTRY_LENGTH];
};

int main() {
    int choice, i;
    int num_entries = 0;
    struct entry diary[MAX_ENTRIES];

    srand(time(NULL));
    for (i = 0; i < MAX_ENTRIES; i++) {
        diary[i].date[0] = '\0';
        diary[i].time[0] = '\0';
        diary[i].content[0] = '\0';
    }

    while (1) {
        printf("Digital Diary\n");
        printf("1. Write entry\n");
        printf("2. Read entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            if (num_entries >= MAX_ENTRIES) {
                printf("Diary is full. Please delete an entry to make space.\n");
            } else {
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", diary[num_entries].date);
                printf("Enter time (HH:MM:SS): ");
                scanf("%s", diary[num_entries].time);
                printf("Enter your entry:\n");
                fgets(diary[num_entries].content, MAX_ENTRY_LENGTH, stdin);
                num_entries++;
                printf("Entry saved.\n");
            }
            break;
        case 2:
            if (num_entries == 0) {
                printf("No entries found.\n");
            } else {
                printf("Diary entries:\n");
                for (i = 0; i < num_entries; i++) {
                    printf("%s %s\n%s\n", diary[i].date, diary[i].time, diary[i].content);
                }
            }
            break;
        case 3:
            printf("Enter keyword to search: ");
            scanf("%s", diary[0].content);
            for (i = 1; i < num_entries; i++) {
                if (strstr(diary[i].content, diary[0].content)!= NULL) {
                    printf("%s %s\n%s\n", diary[i].date, diary[i].time, diary[i].content);
                }
            }
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}