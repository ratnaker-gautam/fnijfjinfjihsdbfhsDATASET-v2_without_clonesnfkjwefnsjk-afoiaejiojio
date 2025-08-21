//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_SUBJECTS 1000
#define MAX_BODIES 5000

typedef struct {
    char email[MAX_EMAILS];
    char subject[MAX_SUBJECTS];
    char body[MAX_BODIES];
} email_t;

int main(int argc, char *argv[]) {
    email_t emails[MAX_EMAILS];
    int num_emails = 0;
    
    printf("Enter email addresses (blank line to finish):\n");
    while (fgets(emails[num_emails].email, MAX_EMAILS, stdin)!= NULL) {
        num_emails++;
        if (num_emails == MAX_EMAILS) {
            printf("Maximum number of emails reached.\n");
            break;
        }
        printf("Enter subject for %s:\n", emails[num_emails - 1].email);
        fgets(emails[num_emails - 1].subject, MAX_SUBJECTS, stdin);
        printf("Enter body for %s:\n", emails[num_emails - 1].email);
        fgets(emails[num_emails - 1].body, MAX_BODIES, stdin);
    }
    
    printf("Enter recipient email address:\n");
    fgets(emails[0].email, MAX_EMAILS, stdin);
    
    printf("Enter sender email address:\n");
    fgets(emails[0].subject, MAX_SUBJECTS, stdin);
    
    printf("Enter email subject:\n");
    fgets(emails[0].body, MAX_BODIES, stdin);
    
    printf("Enter number of emails to send:\n");
    int num_to_send;
    scanf("%d", &num_to_send);
    
    for (int i = 0; i < num_to_send; i++) {
        memcpy(&emails[i], &emails[0], sizeof(email_t));
        printf("Sending email to %s...\n", emails[i].email);
    }
    
    return 0;
}