//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

struct entry {
    char date[20];
    char time[10];
    char content[MAX_ENTRY_LENGTH];
};

int main() {
    FILE *diary;
    char filename[50] = "diary.txt";
    char choice;
    struct entry entry;
    int count = 0;

    diary = fopen(filename, "a+");

    if (diary == NULL) {
        printf("Error: Could not open diary file.\n");
        exit(1);
    }

    while (1) {
        system("clear");
        printf("Digital Diary\n");
        printf("---------------------------------\n");
        printf("1. Write an entry\n");
        printf("2. Read entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        printf("---------------------------------\n");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            printf("Enter date (dd/mm/yyyy): ");
            scanf("%s", entry.date);

            printf("Enter time (hh:mm): ");
            scanf("%s", entry.time);

            printf("Enter content:\n");
            fgets(entry.content, MAX_ENTRY_LENGTH, stdin);

            fprintf(diary, "%s %s\n%s\n", entry.date, entry.time, entry.content);
            printf("Entry saved.\n");
            break;

        case '2':
            rewind(diary);

            while (fgets(entry.date, 20, diary)!= NULL && fgets(entry.time, 10, diary)!= NULL && fgets(entry.content, MAX_ENTRY_LENGTH, diary)!= NULL) {
                printf("%s %s\n%s\n", entry.date, entry.time, entry.content);
            }

            break;

        case '3':
            printf("Enter keyword: ");
            scanf("%s", entry.content);

            rewind(diary);

            while (fgets(entry.date, 20, diary)!= NULL && fgets(entry.time, 10, diary)!= NULL && fgets(entry.content, MAX_ENTRY_LENGTH, diary)!= NULL) {
                if (strstr(entry.content, entry.content)!= NULL) {
                    printf("%s %s\n%s\n", entry.date, entry.time, entry.content);
                }
            }

            break;

        case '4':
            printf("Exiting...\n");
            fclose(diary);
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}