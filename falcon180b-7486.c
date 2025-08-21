//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry *diary, int num_entries, char *date, char *entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: diary is full.\n");
        return;
    }
    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].entry, entry);
    num_entries++;
}

void view_entries(struct entry *diary, int num_entries) {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }
    printf("Diary entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

void delete_entry(struct entry *diary, int *num_entries, char *date) {
    for (int i = 0; i < *num_entries; i++) {
        if (strcmp(date, diary[i].date) == 0) {
            memmove(&diary[i], &diary[i+1], (*num_entries - i - 1) * sizeof(struct entry));
            (*num_entries)--;
            return;
        }
    }
    printf("Error: entry not found.\n");
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(diary, num_entries, "2022-01-01", "New year, new diary!");
    add_entry(diary, num_entries, "2022-01-02", "Bought a new pen for writing.");
    view_entries(diary, num_entries);
    delete_entry(diary, &num_entries, "2022-01-01");
    view_entries(diary, num_entries);

    return 0;
}