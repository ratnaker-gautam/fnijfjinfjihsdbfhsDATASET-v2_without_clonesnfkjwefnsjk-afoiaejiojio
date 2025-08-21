//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* key, char* value) {
    if (num_entries == MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].key, key);
    strcpy(entries[num_entries].value, value);

    num_entries++;
}

void search_entries(char* key) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].key, key) == 0) {
            printf("Value for key '%s': %s\n", key, entries[i].value);
            return;
        }
    }

    printf("No entry found for key '%s'.\n", key);
}

int main() {
    char choice;

    printf("Welcome to the Retro Database Indexing System!\n");
    printf("-------------------------\n");

    while (1) {
        printf("Choose an option:\n");
        printf("A - Add entry\n");
        printf("S - Search entry\n");
        printf("Q - Quit\n");
        scanf("%c", &choice);

        switch (choice) {
        case 'A':
            char key[MAX_KEY_LENGTH];
            char value[MAX_VALUE_LENGTH];

            printf("Enter key (up to %d characters): ", MAX_KEY_LENGTH - 1);
            scanf("%s", key);

            printf("Enter value (up to %d characters): ", MAX_VALUE_LENGTH - 1);
            scanf("%s", value);

            add_entry(key, value);
            break;

        case 'S':
            char search_key[MAX_KEY_LENGTH];

            printf("Enter key to search for: ");
            scanf("%s", search_key);

            search_entries(search_key);
            break;

        case 'Q':
            printf("Goodbye!\n");
            exit(0);

        default:
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}