//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: funny
#include <stdio.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

DiaryEntry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Sorry, diary is full!\n");
        return;
    }

    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].entry, entry);
    num_entries++;
}

void read_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry number!\n");
        return;
    }

    printf("Date: %s\nEntry:\n%s\n", diary[index].date, diary[index].entry);
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry number!\n");
        return;
    }

    for (int i = index; i < num_entries - 1; i++) {
        strcpy(diary[i].date, diary[i+1].date);
        strcpy(diary[i].entry, diary[i+1].entry);
    }

    num_entries--;
}

int main() {
    add_entry("01/01/2021", "New year, new diary!");
    add_entry("02/14/2021", "Happy Valentine's Day to myself!");
    add_entry("03/17/2021", "Feeling lucky on St. Patrick's Day!");

    read_entry(0);
    read_entry(1);
    read_entry(2);

    delete_entry(1);

    read_entry(0);
    read_entry(1);

    return 0;
}