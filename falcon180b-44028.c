//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_NUMBER_LEN 20
#define MAX_ENTRIES 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} entry;

int main() {
    char input[1000];
    int num_entries = 0;
    entry entries[MAX_ENTRIES];

    printf("Welcome to the Phone Book!\n");
    while (1) {
        printf("Enter a command (add, search, quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "add") == 0) {
            printf("Enter name: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = '\0';
            strcpy(entries[num_entries].name, input);

            printf("Enter number: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = '\0';
            strcpy(entries[num_entries].number, input);

            num_entries++;
            if (num_entries >= MAX_ENTRIES) {
                printf("Phone book is full.\n");
            }
        } else if (strcmp(input, "search") == 0) {
            printf("Enter name to search: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = '\0';

            int found = 0;
            for (int i = 0; i < num_entries; i++) {
                if (strcmp(entries[i].name, input) == 0) {
                    printf("Number for %s: %s\n", input, entries[i].number);
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("No entry found.\n");
            }
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}