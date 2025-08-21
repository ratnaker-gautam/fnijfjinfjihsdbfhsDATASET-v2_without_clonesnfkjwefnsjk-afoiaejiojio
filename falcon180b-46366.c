//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char time[10];
    char content[MAX_ENTRY_LENGTH];
};

int main() {
    FILE *fp;
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;
    char filename[50] = "diary.txt";
    char choice;
    char date[20];
    char time[10];
    char content[MAX_ENTRY_LENGTH];

    fp = fopen(filename, "a");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file.\n");
        exit(1);
    }

    while (true) {
        printf("Enter a date (yyyy-mm-dd): ");
        fgets(date, sizeof(date), stdin);
        strtok(date, "-");
        int year = atoi(date);
        strtok(NULL, "-");
        int month = atoi(date);
        strtok(NULL, "-");
        int day = atoi(date);

        printf("Enter a time (hh:mm:ss): ");
        fgets(time, sizeof(time), stdin);

        printf("Enter your diary entry:\n");
        fgets(content, sizeof(content), stdin);

        strcat(content, "\n");

        if (num_entries >= MAX_ENTRIES) {
            printf("Maximum number of entries reached.\n");
            break;
        }

        strcpy(diary[num_entries].date, date);
        strcpy(diary[num_entries].time, time);
        strcpy(diary[num_entries].content, content);

        num_entries++;
    }

    fclose(fp);
    fp = fopen(filename, "r");

    system("clear");

    while (true) {
        printf("Diary entries:\n");
        for (int i = 0; i < num_entries; i++) {
            printf("%s %s\n%s\n\n", diary[i].date, diary[i].time, diary[i].content);
        }

        printf("Press any key to continue or type 'q' to quit.\n");
        scanf(" %c", &choice);

        if (choice == 'q' || choice == 'Q') {
            break;
        }
    }

    fclose(fp);

    return 0;
}