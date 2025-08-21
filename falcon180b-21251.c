//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_SIZE 1024

struct entry {
    char date[20];
    char time[10];
    char content[MAX_ENTRY_SIZE];
};

void add_entry(struct entry* diary, int num_entries, char* content) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(diary[num_entries].date, 20, "%Y-%m-%d", tm);
    strftime(diary[num_entries].time, 10, "%H:%M:%S", tm);
    strncpy(diary[num_entries].content, content, MAX_ENTRY_SIZE);
}

void print_entries(struct entry* diary, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("Date: %s\nTime: %s\nContent:\n%s\n\n", diary[i].date, diary[i].time, diary[i].content);
    }
}

int main() {
    FILE* fp;
    char filename[20] = "diary.txt";
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    fp = fopen(filename, "a");
    if (fp == NULL) {
        fp = fopen(filename, "w");
        fprintf(fp, "Welcome to your digital diary!\n");
        fclose(fp);
        fp = fopen(filename, "a");
    }

    while (1) {
        printf("1. Add entry\n2. Print entries\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char content[MAX_ENTRY_SIZE];
                printf("Enter your diary entry:\n");
                fgets(content, MAX_ENTRY_SIZE, stdin);
                add_entry(diary, num_entries, content);
                num_entries++;
                fprintf(fp, "Date: %s\nTime: %s\nContent:\n%s\n\n", diary[num_entries-1].date, diary[num_entries-1].time, diary[num_entries-1].content);
                fclose(fp);
                fp = fopen(filename, "a");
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