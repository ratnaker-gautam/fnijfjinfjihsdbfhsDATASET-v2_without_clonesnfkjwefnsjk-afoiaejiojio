//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 30
#define MAX_BALANCE_LEN 15
#define MAX_DATE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char balance[MAX_BALANCE_LEN];
    char date[MAX_DATE_LEN];
} entry_t;

typedef struct {
    int total_entries;
    entry_t entries[MAX_ENTRIES];
} pfp_t;

int main() {
    pfp_t pfp = {0, NULL};
    char choice;
    int choice_index = 0;

    // Main menu
    printf("Personal Finance Planner\n");
    printf("1. Add entry\n");
    printf("2. List entries\n");
    printf("3. Edit entry\n");
    printf("4. Delete entry\n");
    printf("5. Quit\n");
    printf("Enter choice (1-5): ");
    scanf(" %c", &choice);

    while (choice!= '5') {
        switch (choice) {
            case '1':
                add_entry(pfp, &choice_index);
                break;
            case '2':
                list_entries(pfp);
                break;
            case '3':
                edit_entry(pfp, &choice_index);
                break;
            case '4':
                delete_entry(pfp, &choice_index);
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
        printf("Enter choice (1-5): ");
        scanf(" %c", &choice);
    }

    return 0;
}

void add_entry(pfp_t *pfp, int *choice_index) {
    entry_t *entry = &(pfp->entries[*choice_index]);
    printf("Enter entry details:\n");
    printf("Name: ");
    scanf(" %s", entry->name);
    printf("Balance: ");
    scanf(" %s", entry->balance);
    printf("Date: ");
    scanf(" %s", entry->date);
    (*choice_index)++;
    return;
}

void list_entries(pfp_t *pfp) {
    int i;
    for (i = 0; i < pfp->total_entries; i++) {
        printf("%d. %s - %s - %s\n", i+1, pfp->entries[i].name, pfp->entries[i].balance, pfp->entries[i].date);
    }
    return;
}

void edit_entry(pfp_t *pfp, int *choice_index) {
    entry_t *entry = &(pfp->entries[*choice_index]);
    printf("Enter new entry details:\n");
    printf("Name: ");
    scanf(" %s", entry->name);
    printf("Balance: ");
    scanf(" %s", entry->balance);
    printf("Date: ");
    scanf(" %s", entry->date);
    return;
}

void delete_entry(pfp_t *pfp, int *choice_index) {
    entry_t *entry = &(pfp->entries[*choice_index]);
    printf("Are you sure you want to delete entry %s (%s)? (y/n): ", entry->name, entry->balance);
    char confirm = getchar();
    if (confirm == 'y' || confirm == 'Y') {
        for (int i = *choice_index; i < pfp->total_entries-1; i++) {
            pfp->entries[i] = pfp->entries[i+1];
        }
        pfp->total_entries--;
    }
    return;
}