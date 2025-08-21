//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

DiaryEntry entries[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char* date, char* entry) {
    if (numEntries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    strncpy(entries[numEntries].date, date, 20);
    strncpy(entries[numEntries].entry, entry, MAX_ENTRY_LENGTH);

    numEntries++;
}

void viewEntries() {
    printf("Digital Diary\n");
    printf("--------------------\n");

    for (int i = 0; i < numEntries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    addEntry("01/01/2022", "New year, new diary!");
    addEntry("02/14/2022", "Happy Valentine's Day!");
    addEntry("03/17/2022", "Feeling lucky on St. Patrick's Day!");
    addEntry("04/01/2022", "April Fools' Day pranks galore!");
    addEntry("05/08/2022", "Happy Mother's Day to all the amazing moms out there!");
    addEntry("06/19/2022", "Celebrating Juneteenth and freedom for all!");
    addEntry("07/04/2022", "Happy Independence Day! Let freedom ring!");
    addEntry("08/15/2022", "Relaxing on a hot summer day...");
    addEntry("09/11/2022", "Remembering the heroes and victims of 9/11.");
    addEntry("10/31/2022", "Trick or treat! Halloween is always a spooky good time!");
    addEntry("11/24/2022", "Gobble gobble! Happy Thanksgiving!");
    addEntry("12/25/2022", "Merry Christmas to all and to all a good night!");

    viewEntries();

    return 0;
}