//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 20

typedef struct contact {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} Contact;

int main() {
    FILE *file;
    Contact contacts[MAX_CONTACTS];
    int num_contacts = 0;

    // Open the phone book file
    file = fopen("phone_book.txt", "r");
    if (file == NULL) {
        printf("Error opening phone book file.\n");
        exit(1);
    }

    // Read the contacts from the file
    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (num_contacts >= MAX_CONTACTS) {
            printf("Phone book is full.\n");
            break;
        }

        // Parse the name and number from the line
        char *name = strtok(line, ":");
        char *number = strtok(NULL, ":");
        if (name == NULL || number == NULL) {
            printf("Invalid contact format: %s\n", line);
            continue;
        }

        // Copy the name and number to the contact struct
        strncpy(contacts[num_contacts].name, name, MAX_NAME_LEN - 1);
        strncpy(contacts[num_contacts].number, number, MAX_NUMBER_LEN - 1);
        contacts[num_contacts].name[MAX_NAME_LEN - 1] = '\0';
        contacts[num_contacts].number[MAX_NUMBER_LEN - 1] = '\0';

        num_contacts++;
    }

    fclose(file);

    // Print the contacts
    printf("Phone Book:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s: %s\n", contacts[i].name, contacts[i].number);
    }

    return 0;
}