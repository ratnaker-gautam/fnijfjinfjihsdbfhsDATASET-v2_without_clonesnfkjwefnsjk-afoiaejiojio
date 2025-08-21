//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: single-threaded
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
    char text[MAX_ENTRY_LENGTH];
};

struct entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(diary[num_entries].date, 20, "%Y-%m-%d", tm);
    strftime(diary[num_entries].time, 20, "%H:%M:%S", tm);
    printf("Enter your diary entry: ");
    fgets(diary[num_entries].text, MAX_ENTRY_LENGTH, stdin);
    num_entries++;
}

void view_entries() {
    printf("Diary entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s %s\n", diary[i].date, diary[i].time, diary[i].text);
    }
}

void search_entries(char *keyword) {
    printf("Search results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].text, keyword)) {
            printf("%s %s %s\n", diary[i].date, diary[i].time, diary[i].text);
        }
    }
}

int main() {
    srand(time(NULL));
    printf("Welcome to your digital diary!\n");
    printf("Press 1 to add an entry, 2 to view entries, 3 to search entries, or 0 to exit.\n");
    int choice = rand() % 4;
    while (choice!= 0) {
        switch (choice) {
            case 1:
                add_entry();
                break;
            case 2:
                view_entries();
                break;
            case 3:
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter a keyword to search: ");
                fgets(keyword, MAX_ENTRY_LENGTH, stdin);
                search_entries(keyword);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\nPress any key to continue...\n");
        getchar();
        choice = rand() % 4;
    }
    return 0;
}