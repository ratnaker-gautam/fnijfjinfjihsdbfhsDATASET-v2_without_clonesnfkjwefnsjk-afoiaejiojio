//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

int main() {
    FILE *fp;
    char filename[30];
    time_t now;
    Entry diary[MAX_ENTRIES];
    int num_entries = 0;
    int i;

    time(&now);
    strftime(filename, 30, "diary_%Y%m%d.txt", localtime(&now));

    fp = fopen(filename, "a");

    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while (fgets(diary[num_entries].date, 20, fp)!= NULL) {
        num_entries++;
    }

    fclose(fp);

    printf("Welcome to your digital diary!\n");

    while (1) {
        printf("Enter your entry for %s:\n", ctime(&now));
        fgets(diary[num_entries].entry, MAX_ENTRY_LENGTH, stdin);

        strcat(diary[num_entries].entry, "\n");

        fp = fopen(filename, "a");

        if (fp == NULL) {
            printf("Error opening file!\n");
            exit(1);
        }

        fprintf(fp, "%s %s\n", ctime(&now), diary[num_entries].entry);

        fclose(fp);

        printf("Entry saved!\n");

        num_entries++;
    }

    return 0;
}