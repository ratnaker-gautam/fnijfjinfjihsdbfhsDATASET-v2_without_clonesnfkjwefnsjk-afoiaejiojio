//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define ENTRY_LENGTH 500

struct entry {
    char date[20];
    char time[20];
    char content[ENTRY_LENGTH];
};

int main() {
    FILE *diary;
    char filename[50] = "diary.txt";
    int count = 0;
    struct entry entries[MAX_ENTRIES];

    diary = fopen(filename, "a");

    if (diary == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    printf("Welcome to your digital diary!\n");
    printf("Please enter your first entry:\n");
    fgets(entries[count].content, ENTRY_LENGTH, stdin);
    strcpy(entries[count].date, "Today");
    strcpy(entries[count].time, "Now");
    fprintf(diary, "%s %s %s\n", entries[count].date, entries[count].time, entries[count].content);
    count++;

    while (count < MAX_ENTRIES) {
        printf("Would you like to add another entry? (y/n): ");
        char choice;
        scanf("%c", &choice);

        if (choice == 'y' || choice == 'Y') {
            printf("Please enter your entry:\n");
            fgets(entries[count].content, ENTRY_LENGTH, stdin);
            strcpy(entries[count].date, "Today");
            strcpy(entries[count].time, "Now");
            fprintf(diary, "%s %s %s\n", entries[count].date, entries[count].time, entries[count].content);
            count++;
        } else {
            break;
        }
    }

    fclose(diary);

    printf("Your diary has been saved.\n");

    return 0;
}