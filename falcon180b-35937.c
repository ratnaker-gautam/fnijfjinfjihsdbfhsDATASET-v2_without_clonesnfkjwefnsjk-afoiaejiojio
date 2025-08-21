//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

int num_entries = 0;
Entry diary[MAX_ENTRIES];

void add_entry(char* date, char* entry) {
    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].entry, entry);
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n%s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    setbuf(stdout, NULL);
    char username[20];
    printf("Enter your name: ");
    scanf("%s", username);

    printf("Welcome to your digital diary, %s!\n", username);

    char choice;
    do {
        printf("\n");
        printf("1. Add an entry\n");
        printf("2. Print entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        switch (choice) {
        case '1':
            char date[20];
            char entry[MAX_ENTRY_LENGTH];
            printf("Enter the date (YYYY-MM-DD): ");
            scanf("%s", date);
            printf("Enter your entry:\n");
            fgets(entry, MAX_ENTRY_LENGTH, stdin);
            entry[strcspn(entry, "\n")] = '\0';
            add_entry(date, entry);
            printf("Entry added.\n");
            break;
        case '2':
            print_entries();
            break;
        case '3':
            printf("Exiting program.\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= '3');

    return 0;
}