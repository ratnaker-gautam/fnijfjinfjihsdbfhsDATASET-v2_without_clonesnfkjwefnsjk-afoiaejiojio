//Gemma-7B DATASET v1.0 Category: Mailing list manager ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of emails that can be stored
#define MAX_Emails 100

// Define the structure of an email
typedef struct Email {
    char *subject;
    char *from;
    char *to;
    char *body;
    struct Email *next;
} Email;

// Function to add an email to the list
void addEmail(Email **head) {
    // Allocate memory for the new email
    Email *newEmail = malloc(sizeof(Email));

    // Get the subject, from, to, and body of the email
    printf("Enter the subject: ");
    newEmail->subject = malloc(100);
    scanf("%s", newEmail->subject);

    printf("Enter the sender's address: ");
    newEmail->from = malloc(100);
    scanf("%s", newEmail->from);

    printf("Enter the recipient's address: ");
    newEmail->to = malloc(100);
    scanf("%s", newEmail->to);

    printf("Enter the email body: ");
    newEmail->body = malloc(100);
    scanf("%s", newEmail->body);

    // Add the new email to the list
    if (*head == NULL) {
        *head = newEmail;
    } else {
        (*head)->next = newEmail;
    }
}

// Function to print the list of emails
void printEmails(Email *head) {
    // Iterate over the list of emails
    Email *currentEmail = head;
    while (currentEmail) {
        // Print the subject, from, to, and body of the email
        printf("Subject: %s\n", currentEmail->subject);
        printf("From: %s\n", currentEmail->from);
        printf("To: %s\n", currentEmail->to);
        printf("Body: %s\n\n", currentEmail->body);
    }
}

int main() {
    // Create a linked list of emails
    Email *head = NULL;

    // Add some emails to the list
    addEmail(&head);
    addEmail(&head);
    addEmail(&head);

    // Print the list of emails
    printEmails(head);

    return 0;
}