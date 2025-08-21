//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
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
        printf("%s:\n%s\n\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    srand(time(NULL));

    char username[20];
    printf("Enter your name: ");
    scanf("%s", username);

    char date[20];
    time_t now = time(NULL);
    strftime(date, 20, "%Y-%m-%d", localtime(&now));

    add_entry(date, "Hello, World!");

    int choice;
    do {
        printf("\n%s's Digital Diary\n", username);
        printf("1. Add entry\n2. View entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char date_input[20];
                char entry_input[MAX_ENTRY_LENGTH];
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date_input);
                printf("Enter entry: ");
                fgets(entry_input, MAX_ENTRY_LENGTH, stdin);
                entry_input[strcspn(entry_input, "\n")] = '\0';
                add_entry(date_input, entry_input);
                break;
            case 2:
                print_entries();
                break;
            case 3:
                printf("Goodbye, %s!\n", username);
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}