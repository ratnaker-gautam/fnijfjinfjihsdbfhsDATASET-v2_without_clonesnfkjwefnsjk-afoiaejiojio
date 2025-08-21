//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[11];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

int main() {
    FILE *diary;
    char filename[20] = "diary.txt";
    int numEntries = 0;
    Entry entries[MAX_ENTRIES];

    diary = fopen(filename, "r");
    if (diary == NULL) {
        printf("Error: could not open diary file.\n");
        return 1;
    }

    while (fscanf(diary, "%s %s\n", entries[numEntries].date, entries[numEntries].entry)!= EOF) {
        numEntries++;
    }

    fclose(diary);

    diary = fopen(filename, "a");
    if (diary == NULL) {
        printf("Error: could not open diary file for writing.\n");
        return 1;
    }

    char date[11];
    time_t now = time(NULL);
    strftime(date, 11, "%Y-%m-%d", localtime(&now));

    fprintf(diary, "%s %s\n", date, "Starting new entry...");

    int i;
    for (i = 0; i < numEntries; i++) {
        fprintf(diary, "%s %s\n", entries[i].date, entries[i].entry);
    }

    fprintf(diary, "%s %s\n", date, "End of entries. ");

    fclose(diary);

    return 0;
}