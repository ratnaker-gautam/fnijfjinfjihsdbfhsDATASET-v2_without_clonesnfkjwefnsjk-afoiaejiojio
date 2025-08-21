//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

void addEntry(DiaryEntry *diary, int numEntries, char *date, char *entry) {
    strcpy(diary[numEntries].date, date);
    strcpy(diary[numEntries].entry, entry);
}

void printEntry(DiaryEntry entry) {
    printf("%s - %s\n", entry.date, entry.entry);
}

void printDiary(DiaryEntry *diary, int numEntries) {
    for (int i = 0; i < numEntries; i++) {
        printEntry(diary[i]);
    }
}

int compareDates(const void *a, const void *b) {
    DiaryEntry da = *(DiaryEntry *)a;
    DiaryEntry db = *(DiaryEntry *)b;
    return strcmp(da.date, db.date);
}

void sortDiary(DiaryEntry *diary, int numEntries) {
    qsort(diary, numEntries, sizeof(DiaryEntry), compareDates);
}

int main() {
    int numEntries = 0;
    DiaryEntry diary[MAX_ENTRIES];
    char entry[MAX_ENTRY_LENGTH];
    time_t now;

    while (numEntries < MAX_ENTRIES) {
        printf("Enter an entry (leave blank to stop):\n");
        fgets(entry, MAX_ENTRY_LENGTH, stdin);
        if (strlen(entry) == 0) {
            break;
        }
        time(&now);
        strftime(diary[numEntries].date, 20, "%Y-%m-%d", localtime(&now));
        strcpy(diary[numEntries].entry, entry);
        numEntries++;
    }

    sortDiary(diary, numEntries);
    printf("Sorted diary:\n");
    printDiary(diary, numEntries);

    return 0;
}