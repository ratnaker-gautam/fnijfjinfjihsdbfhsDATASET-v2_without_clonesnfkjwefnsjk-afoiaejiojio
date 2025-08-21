//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n%s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));
    char* entries_file = "entries.txt";
    FILE* fp = fopen(entries_file, "r");

    if (fp == NULL) {
        printf("No entries found.\n");
        return 0;
    }

    char line[MAX_ENTRY_LENGTH];
    while (fgets(line, MAX_ENTRY_LENGTH, fp)!= NULL) {
        char* date = strtok(line, ",");
        char* entry = strtok(NULL, ",");
        add_entry(date, entry);
    }

    fclose(fp);

    int choice;
    do {
        printf("\n1. Add entry\n2. Print entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char date[20];
                char entry[MAX_ENTRY_LENGTH];
                printf("Enter date (dd/mm/yyyy): ");
                scanf("%s", date);
                printf("Enter entry:\n");
                scanf("%[^\n]", entry);
                add_entry(date, entry);
                printf("Entry added.\n");
                break;
            case 2:
                print_entries();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}