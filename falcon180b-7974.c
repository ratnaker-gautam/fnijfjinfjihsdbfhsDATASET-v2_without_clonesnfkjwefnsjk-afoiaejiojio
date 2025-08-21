//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    char date[20];
    char time[20];
    char title[100];
    char text[500];
};

void add_entry(struct entry *diary, int num_entries, char *title, char *text) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(diary[num_entries].date, 20, "%Y-%m-%d", tm);
    strftime(diary[num_entries].time, 20, "%H:%M:%S", tm);
    strncpy(diary[num_entries].title, title, 100);
    strncpy(diary[num_entries].text, text, 500);
    num_entries++;
}

void print_entries(struct entry *diary, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s\n%s\n", diary[i].date, diary[i].time, diary[i].text);
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    printf("Welcome to the Digital Diary!\n");

    while (1) {
        printf("\n");
        printf("1. Add an entry\n");
        printf("2. View entries\n");
        printf("3. Quit\n");
        printf("\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char title[100], text[500];
            printf("Enter the title: ");
            scanf("%s", title);
            printf("Enter the text: ");
            scanf("%s", text);
            add_entry(diary, num_entries, title, text);
            break;

        case 2:
            print_entries(diary, num_entries);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}