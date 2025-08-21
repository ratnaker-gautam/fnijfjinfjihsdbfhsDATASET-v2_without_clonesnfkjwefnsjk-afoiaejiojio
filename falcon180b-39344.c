//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char time[10];
    char content[MAX_ENTRY_LENGTH];
};

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;
    FILE *fp;

    fp = fopen("diary.txt", "r");

    if (fp == NULL) {
        printf("Error: Diary file not found.\n");
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    char buffer[MAX_ENTRY_LENGTH];
    while (fgets(buffer, MAX_ENTRY_LENGTH, fp)!= NULL) {
        strcpy(diary[num_entries].content, buffer);
        strcpy(diary[num_entries].date, "");
        strcpy(diary[num_entries].time, "");
        num_entries++;
    }

    fclose(fp);

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char date[20];
    strftime(date, 20, "%Y-%m-%d", t);

    while (1) {
        printf("Enter your thoughts:\n");
        fgets(buffer, MAX_ENTRY_LENGTH, stdin);
        strcpy(diary[num_entries].content, buffer);
        strcpy(diary[num_entries].date, date);
        strcpy(diary[num_entries].time, "");
        num_entries++;

        if (num_entries == MAX_ENTRIES) {
            printf("Diary is full. Exiting...\n");
            break;
        }

        printf("Do you want to add a timestamp? (y/n)\n");
        char choice;
        scanf("%c", &choice);

        if (choice == 'y' || choice == 'Y') {
            time_t now = time(NULL);
            struct tm *t = localtime(&now);
            strftime(diary[num_entries-1].time, 10, "%H:%M:%S", t);
        }
    }

    fp = fopen("diary.txt", "w");

    if (fp == NULL) {
        printf("Error: Failed to open diary file for writing.\n");
        exit(1);
    }

    for (int i = 0; i < num_entries; i++) {
        fprintf(fp, "%s %s %s\n", diary[i].date, diary[i].time, diary[i].content);
    }

    fclose(fp);

    printf("Diary saved.\n");

    return 0;
}