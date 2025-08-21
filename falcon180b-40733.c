//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: unmistakable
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
struct entry entries[MAX_ENTRIES];

void add_entry(char* date, char* time, char* content) {
    struct tm tm;
    strptime(date, "%Y-%m-%d", &tm);
    strptime(time, "%H:%M:%S", &tm);
    int year = tm.tm_year + 1900;
    int month = tm.tm_mon + 1;
    int day = tm.tm_mday;
    int hour = tm.tm_hour;
    int minute = tm.tm_min;
    int second = tm.tm_sec;
    sprintf(entries[num_entries].date, "%04d-%02d-%02d", year, month, day);
    sprintf(entries[num_entries].time, "%02d:%02d:%02d", hour, minute, second);
    strncpy(entries[num_entries].content, content, MAX_ENTRY_LENGTH);
    num_entries++;
}

void view_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s %s\n", entries[i].date, entries[i].time, entries[i].content);
    }
}

void search_entries(char* keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].content, keyword)) {
            printf("%s %s %s\n", entries[i].date, entries[i].time, entries[i].content);
        }
    }
}

int main() {
    char choice;
    do {
        system("clear");
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char date[20], time[20];
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter time (HH:MM:SS): ");
                scanf("%s", time);
                char content[MAX_ENTRY_LENGTH];
                printf("Enter content: ");
                scanf("%s", content);
                add_entry(date, time, content);
                break;
            case '2':
                view_entries();
                break;
            case '3':
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= '4');

    return 0;
}