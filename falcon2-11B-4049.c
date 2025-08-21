//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 100

typedef struct {
    char date[10];
    char content[MAX_LENGTH];
} Entry;

typedef struct {
    int count;
    Entry entries[MAX_ENTRIES];
} Diary;

int searchEntry(Diary *diary, char *entry) {
    int i;
    for (i = 0; i < diary->count; i++) {
        if (strcmp(diary->entries[i].content, entry) == 0) {
            return 1;
        }
    }
    return 0;
}

int addEntry(Diary *diary, char *date, char *content) {
    int i;
    for (i = 0; i < diary->count; i++) {
        if (strcmp(diary->entries[i].date, date) == 0) {
            return 0;
        }
    }
    diary->entries[diary->count].date[0] = '\0';
    diary->entries[diary->count].content[0] = '\0';
    strcpy(diary->entries[diary->count].date, date);
    strcpy(diary->entries[diary->count].content, content);
    diary->count++;
    return 1;
}

int deleteEntry(Diary *diary, char *date) {
    int i;
    for (i = 0; i < diary->count; i++) {
        if (strcmp(diary->entries[i].date, date) == 0) {
            for (int j = i; j < diary->count - 1; j++) {
                diary->entries[j] = diary->entries[j + 1];
            }
            diary->count--;
            return 1;
        }
    }
    return 0;
}

int printEntries(Diary *diary) {
    int i;
    printf("Date\tContent\n");
    for (i = 0; i < diary->count; i++) {
        printf("%s\t%s\n", diary->entries[i].date, diary->entries[i].content);
    }
    return 1;
}

int main() {
    Diary diary;
    diary.count = 0;

    char date[10], content[MAX_LENGTH];
    int option = 0;

    while (1) {
        printf("1. Add entry\n2. Delete entry\n3. Search entry\n4. Print entries\n5. Exit\n");
        printf("Enter option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter date (mm/dd/yy): ");
                scanf("%s", date);
                printf("Enter content: ");
                scanf("%s", content);
                if (addEntry(&diary, date, content) == 0) {
                    printf("Entry already exists.\n");
                }
                break;
            case 2:
                printf("Enter date (mm/dd/yy): ");
                scanf("%s", date);
                if (deleteEntry(&diary, date) == 0) {
                    printf("Entry not found.\n");
                }
                break;
            case 3:
                printf("Enter date (mm/dd/yy): ");
                scanf("%s", date);
                if (searchEntry(&diary, date) == 0) {
                    printf("Entry not found.\n");
                }
                break;
            case 4:
                printEntries(&diary);
                break;
            case 5:
                return 0;
        }
    }

    return 0;
}