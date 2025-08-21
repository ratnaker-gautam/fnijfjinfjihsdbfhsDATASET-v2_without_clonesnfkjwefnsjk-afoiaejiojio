//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAILS 1000

// Define the structure for each email address
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
} Email;

// Function to add an email address to the list
void addEmail(Email* list, int* numEmails, char* name, char* email) {
    // Check if the list is full
    if (*numEmails >= MAX_EMAILS) {
        printf("Error: List is full!\n");
        return;
    }

    // Add the email address to the list
    strcpy(list[*numEmails].name, name);
    strcpy(list[*numEmails].email, email);

    // Increment the number of emails in the list
    (*numEmails)++;
}

// Function to remove an email address from the list
void removeEmail(Email* list, int* numEmails, char* name) {
    // Search for the email address in the list
    int i;
    for (i = 0; i < *numEmails; i++) {
        if (strcmp(list[i].name, name) == 0) {
            // Remove the email address from the list
            memmove(&list[i], &list[i+1], (*numEmails - i - 1) * sizeof(Email));

            // Decrement the number of emails in the list
            (*numEmails)--;

            return;
        }
    }

    // Email address not found
    printf("Error: Email address not found!\n");
}

// Function to print the list of email addresses
void printList(Email* list, int numEmails) {
    int i;
    for (i = 0; i < numEmails; i++) {
        printf("%s <%s>\n", list[i].name, list[i].email);
    }
}

// Main function
int main() {
    Email list[MAX_EMAILS];
    int numEmails = 0;

    // Initialize the list
    strcpy(list[0].name, "John Doe");
    strcpy(list[0].email, "john.doe@example.com");
    numEmails = 1;

    // Add more email addresses to the list
    addEmail(list, &numEmails, "Jane Doe", "jane.doe@example.com");
    addEmail(list, &numEmails, "Bob Smith", "bob.smith@example.com");

    // Print the list of email addresses
    printf("Mailing List:\n");
    printList(list, numEmails);

    // Remove an email address from the list
    removeEmail(list, &numEmails, "Jane Doe");

    // Print the updated list of email addresses
    printf("\nUpdated Mailing List:\n");
    printList(list, numEmails);

    return 0;
}