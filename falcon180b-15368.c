//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char time[10];
    char entry[ENTRY_LENGTH];
} Entry;

int main() {
    FILE *file;
    char filename[30];
    int choice, i;
    time_t now;
    Entry diary[MAX_ENTRIES];

    printf("Welcome to your digital diary!\n");

    // initialize diary
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(diary[i].date, "");
        strcpy(diary[i].time, "");
        strcpy(diary[i].entry, "");
    }

    // prompt user for filename
    printf("Please enter a filename for your diary: ");
    scanf("%s", filename);

    // open file for writing
    file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // write header to file
    fprintf(file, "Date\tTime\tEntry\n");

    while (1) {
        // prompt user for choice
        printf("\nChoose an option:\n1. Write a new entry\n2. Read previous entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            // get current date and time
            time(&now);
            strftime(diary[0].date, 20, "%Y-%m-%d", localtime(&now));
            strftime(diary[0].time, 10, "%H:%M:%S", localtime(&now));

            // prompt user for entry
            printf("Write your entry:\n");
            fgets(diary[0].entry, ENTRY_LENGTH, stdin);

            // write entry to file
            fprintf(file, "%s\t%s\t%s\n", diary[0].date, diary[0].time, diary[0].entry);
            fflush(file);

            printf("Entry saved.\n");
            break;

        case 2:
            // read previous entries
            rewind(file);

            printf("\nPrevious entries:\n");

            while (fscanf(file, "%s\t%s\t%s\n", diary[i].date, diary[i].time, diary[i].entry)!= EOF) {
                printf("%s %s\n%s\n", diary[i].date, diary[i].time, diary[i].entry);
            }

            break;

        case 3:
            // exit program
            printf("Exiting program.\n");
            exit(0);

        default:
            // invalid choice
            printf("Invalid choice. Please try again.\n");
            break;
        }
    }

    return 0;
}