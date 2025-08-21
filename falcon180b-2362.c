//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char time[10];
    char entry[MAX_ENTRY_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* time, char* entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void view_entries() {
    int i;
    for(i=0; i<num_entries; i++) {
        printf("%s %s\n%s\n\n", entries[i].date, entries[i].time, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));
    int choice;

    do {
        system("clear");
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                char date[20];
                char time[10];
                char entry[MAX_ENTRY_LENGTH];

                printf("Enter date (dd/mm/yyyy): ");
                scanf("%s", date);

                printf("Enter time (hh:mm:ss): ");
                scanf("%s", time);

                printf("Enter your entry:\n");
                fgets(entry, MAX_ENTRY_LENGTH, stdin);
                entry[strcspn(entry, "\n")] = '\0'; // remove newline character

                add_entry(date, time, entry);
                printf("Entry added successfully!\n");
                break;

            case 2:
                view_entries();
                break;

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while(choice!= 3);

    return 0;
}