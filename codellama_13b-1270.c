//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: Donald Knuth
/*
 * A unique C Phone Book example program in a Donald Knuth style
 */
#include <stdio.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 32
#define MAX_PHONE_NUMBER_LENGTH 16

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} PhoneBookEntry;

int main() {
    PhoneBookEntry entries[MAX_ENTRIES];
    int num_entries = 0;

    // Initialize the phone book entries
    for (int i = 0; i < MAX_ENTRIES; i++) {
        strcpy(entries[i].name, "");
        strcpy(entries[i].phone_number, "");
    }

    // Print the phone book menu
    printf("Welcome to the phone book!\n");
    printf("1. Add a new entry\n");
    printf("2. Search for an entry\n");
    printf("3. Delete an entry\n");
    printf("4. Print the phone book\n");
    printf("5. Quit\n");

    // Read the user's selection
    int selection;
    scanf("%d", &selection);

    // Perform the selected action
    switch (selection) {
        case 1:
            // Add a new entry
            printf("Enter the name: ");
            scanf("%s", entries[num_entries].name);
            printf("Enter the phone number: ");
            scanf("%s", entries[num_entries].phone_number);
            num_entries++;
            break;
        case 2:
            // Search for an entry
            printf("Enter the name to search for: ");
            char name[MAX_NAME_LENGTH];
            scanf("%s", name);
            int found = 0;
            for (int i = 0; i < num_entries; i++) {
                if (strcmp(entries[i].name, name) == 0) {
                    printf("Phone number: %s\n", entries[i].phone_number);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("Entry not found.\n");
            }
            break;
        case 3:
            // Delete an entry
            printf("Enter the name to delete: ");
            char name_to_delete[MAX_NAME_LENGTH];
            scanf("%s", name_to_delete);
            int deleted = 0;
            for (int i = 0; i < num_entries; i++) {
                if (strcmp(entries[i].name, name_to_delete) == 0) {
                    for (int j = i; j < num_entries - 1; j++) {
                        entries[j] = entries[j + 1];
                    }
                    num_entries--;
                    deleted = 1;
                    break;
                }
            }
            if (!deleted) {
                printf("Entry not found.\n");
            }
            break;
        case 4:
            // Print the phone book
            printf("Phone Book:\n");
            for (int i = 0; i < num_entries; i++) {
                printf("%s: %s\n", entries[i].name, entries[i].phone_number);
            }
            break;
        case 5:
            // Quit
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid selection.\n");
    }

    return 0;
}