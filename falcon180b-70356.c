//Falcon-180B DATASET v1.0 Category: Email Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//Struct for email data
typedef struct {
    char name[100];
    char email[100];
    int num_emails;
} email_data;

//Function to add email data
void add_email(email_data *emails, int *num_emails, char *name, char *email) {
    strcpy(emails[*num_emails].name, name);
    strcpy(emails[*num_emails].email, email);
    emails[*num_emails].num_emails = 1;
    (*num_emails)++;
}

//Function to search for email data
int search_email(email_data *emails, int num_emails, char *email) {
    int i;
    for(i=0;i<num_emails;i++) {
        if(strcmp(emails[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

//Function to send email
void send_email(email_data *emails, int num_emails, char *name, char *email, char *subject, char *message) {
    int i;
    i = search_email(emails, num_emails, email);
    if(i!= -1) {
        printf("Sending email to %s...\n", emails[i].name);
        printf("Subject: %s\n", subject);
        printf("Message:\n%s\n", message);
    } else {
        printf("Email address not found.\n");
    }
}

//Main function
int main() {
    email_data emails[100];
    int num_emails = 0;

    add_email(emails, &num_emails, "John Doe", "john.doe@example.com");
    add_email(emails, &num_emails, "Jane Doe", "jane.doe@example.com");

    char name[100];
    char email[100];
    char subject[100];
    char message[1000];

    while(1) {
        printf("\nEnter name: ");
        scanf("%s", name);
        printf("Enter email: ");
        scanf("%s", email);
        printf("Enter subject: ");
        scanf("%s", subject);
        printf("Enter message: ");
        scanf("%[^\n]", message);

        send_email(emails, num_emails, name, email, subject, message);
    }

    return 0;
}