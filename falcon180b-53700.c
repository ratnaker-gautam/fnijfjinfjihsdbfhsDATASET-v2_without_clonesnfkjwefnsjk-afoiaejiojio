//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char time[10];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry;

void add_entry(diary_entry* diary, int num_entries, char* date, char* time, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].time, time);
    strcpy(diary[num_entries].entry, entry);

    num_entries++;
}

void print_entries(diary_entry* diary, int num_entries) {
    printf("Date\t\tTime\t\tEntry\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t\t%s\t\t%s\n", diary[i].date, diary[i].time, diary[i].entry);
    }
}

int main() {
    diary_entry diary[MAX_ENTRIES];
    int num_entries = 0;

    char* current_date = malloc(20 * sizeof(char));
    char* current_time = malloc(10 * sizeof(char));

    time_t now = time(NULL);
    strftime(current_date, 20, "%Y-%m-%d", localtime(&now));
    strftime(current_time, 10, "%H:%M:%S", localtime(&now));

    add_entry(diary, num_entries, current_date, current_time, "Started using digital diary");

    int choice;
    do {
        printf("\nOptions:\n");
        printf("1. Add entry\n2. Print entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char date[20];
                char time[10];
                char entry[MAX_ENTRY_LENGTH];

                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);

                printf("Enter time (HH:MM:SS): ");
                scanf("%s", time);

                printf("Enter entry: ");
                scanf("%[^\n]", entry);

                add_entry(diary, num_entries, date, time, entry);
                num_entries++;
                break;

            case 2:
                print_entries(diary, num_entries);
                break;

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice!= 3);

    free(current_date);
    free(current_time);

    return 0;
}