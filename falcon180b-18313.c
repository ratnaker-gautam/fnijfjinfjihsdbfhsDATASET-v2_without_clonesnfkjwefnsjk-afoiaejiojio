//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: cheerful
/* C Phone Book Example Program */
#include <stdio.h>
#include <string.h>

#define MAX_ENTRIES 1000 // Maximum number of entries in the phone book

struct entry {
    char name[50]; // Name of the person
    char phone[15]; // Phone number
};

int main() {
    int i, choice, found = 0;
    char search_name[50];
    struct entry phonebook[MAX_ENTRIES]; // Array to store phone book entries

    /* Initialize the phone book */
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(phonebook[i].name, "");
        strcpy(phonebook[i].phone, "");
    }

    /* Get user input for phone book entries */
    printf("Welcome to the Phone Book!\n");
    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add a new entry\n");
        printf("2. Search for an entry\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nEnter name: ");
                scanf("%s", phonebook[i].name);
                printf("Enter phone number: ");
                scanf("%s", phonebook[i].phone);
                i++;
                break;

            case 2:
                printf("\nEnter name to search: ");
                scanf("%s", search_name);

                for (int j = 0; j < i; j++) {
                    if (strcmp(phonebook[j].name, search_name) == 0) {
                        printf("\nName: %s\nPhone number: %s\n", phonebook[j].name, phonebook[j].phone);
                        found = 1;
                        break;
                    }
                }

                if (!found) {
                    printf("\nNo entry found.\n");
                }
                break;

            case 3:
                printf("\nThank you for using the Phone Book!\n");
                return 0;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}