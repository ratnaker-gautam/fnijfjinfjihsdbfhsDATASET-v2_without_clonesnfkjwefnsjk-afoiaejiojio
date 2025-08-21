//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char time[10];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* time, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Digital diary is full!\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].entry, entry);

    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries found!\n");
        return;
    }

    printf("\nDigital Diary:\n");
    printf("--------------------\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s %s - %s\n", entries[i].date, entries[i].time, entries[i].entry);
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("No entries found!\n");
        return;
    }

    printf("\nSearch Results:\n");
    printf("--------------------\n");

    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("%s %s - %s\n", entries[i].date, entries[i].time, entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        printf("\nDigital Diary Menu:\n");
        printf("--------------------\n");
        printf("1. Add an entry\n");
        printf("2. View all entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");
        printf("--------------------\n");

        int choice = rand() % 4;

        switch(choice) {
            case 0:
                add_entry("01/01/2022", "12:00:00", "Hello world!");
                break;
            case 1:
                view_entries();
                break;
            case 2:
                search_entries("world");
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}