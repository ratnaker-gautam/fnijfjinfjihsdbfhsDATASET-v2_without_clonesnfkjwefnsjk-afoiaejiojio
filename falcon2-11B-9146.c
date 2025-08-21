//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_PASSWORD_LENGTH 64
#define MAX_NAME_LENGTH 64
#define MAX_CONTACTS_LENGTH 256
#define MAX_SUBJECT_LENGTH 256

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char name[MAX_NAME_LENGTH];
    char contacts[MAX_CONTACTS_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_CONTACTS_LENGTH];
} Email;

Email sendEmail(Email email) {
    Email newEmail;
    strcpy(newEmail.email, email.email);
    strcpy(newEmail.password, email.password);
    strcpy(newEmail.name, email.name);
    strcpy(newEmail.contacts, email.contacts);
    strcpy(newEmail.subject, email.subject);
    strcpy(newEmail.message, email.message);
    return newEmail;
}

int main() {
    Email myEmail;
    printf("Enter your email address: ");
    fgets(myEmail.email, sizeof(myEmail.email), stdin);
    myEmail.email[strcspn(myEmail.email, "\n")] = 0;

    printf("Enter your password: ");
    fgets(myEmail.password, sizeof(myEmail.password), stdin);
    myEmail.password[strcspn(myEmail.password, "\n")] = 0;

    printf("Enter your name: ");
    fgets(myEmail.name, sizeof(myEmail.name), stdin);
    myEmail.name[strcspn(myEmail.name, "\n")] = 0;

    printf("Enter the contact's email address: ");
    fgets(myEmail.contacts, sizeof(myEmail.contacts), stdin);
    myEmail.contacts[strcspn(myEmail.contacts, "\n")] = 0;

    printf("Enter the subject of the email: ");
    fgets(myEmail.subject, sizeof(myEmail.subject), stdin);
    myEmail.subject[strcspn(myEmail.subject, "\n")] = 0;

    printf("Enter the message: ");
    fgets(myEmail.message, sizeof(myEmail.message), stdin);
    myEmail.message[strcspn(myEmail.message, "\n")] = 0;

    Email sentEmail = sendEmail(myEmail);

    printf("Email has been sent!\n");

    return 0;
}