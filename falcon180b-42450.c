//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAILS_PER_USER 10
#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 1000

typedef struct email_t {
    char to[MAX_NAME_LEN];
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
} Email;

typedef struct user_t {
    char name[MAX_NAME_LEN];
    Email emails[MAX_EMAILS_PER_USER];
    int num_emails;
} User;

void add_email(User *user, Email *email) {
    user->emails[user->num_emails++] = *email;
}

void send_emails(User *user) {
    for (int i = 0; i < user->num_emails; i++) {
        printf("Sending email to %s with subject '%s' and body '%s'\n",
               user->emails[i].to,
               user->emails[i].subject,
               user->emails[i].body);
    }
}

int main() {
    User user;
    strcpy(user.name, "John Doe");

    Email email1;
    strcpy(email1.to, "johndoe@example.com");
    strcpy(email1.subject, "Test Email");
    strcpy(email1.body, "Hello, this is a test email!");
    add_email(&user, &email1);

    Email email2;
    strcpy(email2.to, "janedoe@example.com");
    strcpy(email2.subject, "Another Test Email");
    strcpy(email2.body, "Hi Jane, this is another test email!");
    add_email(&user, &email2);

    send_emails(&user);

    return 0;
}