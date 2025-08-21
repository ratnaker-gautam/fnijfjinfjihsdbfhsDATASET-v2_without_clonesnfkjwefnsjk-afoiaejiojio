//Falcon-180B DATASET v1.0 Category: Email Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10

typedef struct {
    char name[MAX_SUBJECT_LENGTH];
    char email[MAX_SUBJECT_LENGTH];
} recipient;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_recipients;
    recipient recipients[MAX_RECIPIENTS];
} email;

int main() {
    email my_email;
    int i, j;

    // Initialize variables
    strcpy(my_email.subject, "");
    strcpy(my_email.body, "");
    my_email.num_recipients = 0;

    // Get user input for subject
    printf("Enter the subject of your email (up to %d characters):\n", MAX_SUBJECT_LENGTH - 1);
    fgets(my_email.subject, MAX_SUBJECT_LENGTH, stdin);
    my_email.subject[strcspn(my_email.subject, "\n")] = '\0';

    // Get user input for body
    printf("Enter the body of your email (up to %d characters):\n", MAX_BODY_LENGTH - 1);
    fgets(my_email.body, MAX_BODY_LENGTH, stdin);
    my_email.body[strcspn(my_email.body, "\n")] = '\0';

    // Get user input for recipients
    printf("Enter the email addresses of the recipients (up to %d recipients):\n", MAX_RECIPIENTS);
    for (i = 0; i < MAX_RECIPIENTS; i++) {
        printf("Recipient %d:\n", i+1);
        fgets(my_email.recipients[i].email, MAX_SUBJECT_LENGTH, stdin);
        my_email.recipients[i].email[strcspn(my_email.recipients[i].email, "\n")] = '\0';
        printf("Recipient's name:\n");
        fgets(my_email.recipients[i].name, MAX_SUBJECT_LENGTH, stdin);
        my_email.recipients[i].name[strcspn(my_email.recipients[i].name, "\n")] = '\0';
        my_email.num_recipients++;
    }

    // Send the email
    for (i = 0; i < my_email.num_recipients; i++) {
        printf("Sending email to %s (%s)...\n", my_email.recipients[i].name, my_email.recipients[i].email);
    }

    return 0;
}