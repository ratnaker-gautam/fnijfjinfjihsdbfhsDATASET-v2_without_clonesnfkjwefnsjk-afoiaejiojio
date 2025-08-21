//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: intelligent
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

contact_t contacts[] = {
    {"Alice", "555-1234"},
    {"Bob", "555-5678"},
    {"Charlie", "555-9012"},
    {"David", "555-1111"},
    {"Eve", "555-2345"}
};

int main() {
    int i, j;
    char search_name[MAX_NAME_LENGTH];
    char search_phone_number[MAX_PHONE_NUMBER_LENGTH];

    printf("Welcome to the Phone Book!\n");

    printf("Listing all contacts...\n");
    for (i = 0; i < sizeof(contacts) / sizeof(contacts[0]); i++) {
        printf("%d. %s %s\n", i + 1, contacts[i].name, contacts[i].phoneNumber);
    }

    printf("Searching for a contact...\n");
    printf("Enter the name or phone number to search: ");
    fgets(search_name, MAX_NAME_LENGTH, stdin);
    printf("Enter the name or phone number to search: ");
    fgets(search_phone_number, MAX_PHONE_NUMBER_LENGTH, stdin);

    for (i = 0; i < sizeof(contacts) / sizeof(contacts[0]); i++) {
        if (strcmp(search_name, contacts[i].name) == 0 ||
                strcmp(search_phone_number, contacts[i].phoneNumber) == 0) {
            printf("%d. %s %s\n", i + 1, contacts[i].name, contacts[i].phoneNumber);
            break;
        }
    }

    if (i == sizeof(contacts) / sizeof(contacts[0])) {
        printf("No match found. Please try again.\n");
    }

    return 0;
}