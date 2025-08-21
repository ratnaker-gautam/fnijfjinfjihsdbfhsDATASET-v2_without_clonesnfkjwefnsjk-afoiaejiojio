//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_EMAILS 1000

struct user {
    char name[32];
    char email[32];
    int subscribed;
};

struct email {
    char subject[64];
    char body[1024];
    int sent;
};

struct mailing_list {
    struct user users[MAX_USERS];
    struct email emails[MAX_EMAILS];
    int num_users;
    int num_emails;
};

struct mailing_list ml;

void init_mailing_list() {
    ml.num_users = 0;
    ml.num_emails = 0;
}

int add_user(char *name, char *email) {
    if (ml.num_users >= MAX_USERS) {
        return -1;
    }

    strcpy(ml.users[ml.num_users].name, name);
    strcpy(ml.users[ml.num_users].email, email);
    ml.users[ml.num_users].subscribed = 1;
    ml.num_users++;

    return 0;
}

int remove_user(char *name) {
    int i;

    for (i = 0; i < ml.num_users; i++) {
        if (strcmp(ml.users[i].name, name) == 0) {
            ml.users[i] = ml.users[ml.num_users - 1];
            ml.num_users--;
            return 0;
        }
    }

    return -1;
}

int add_email(char *subject, char *body) {
    if (ml.num_emails >= MAX_EMAILS) {
        return -1;
    }

    strcpy(ml.emails[ml.num_emails].subject, subject);
    strcpy(ml.emails[ml.num_emails].body, body);
    ml.emails[ml.num_emails].sent = 0;
    ml.num_emails++;

    return 0;
}

int remove_email(char *subject) {
    int i;

    for (i = 0; i < ml.num_emails; i++) {
        if (strcmp(ml.emails[i].subject, subject) == 0) {
            ml.emails[i] = ml.emails[ml.num_emails - 1];
            ml.num_emails--;
            return 0;
        }
    }

    return -1;
}

int send_email(char *subject, char *body) {
    int i;

    for (i = 0; i < ml.num_users; i++) {
        if (ml.users[i].subscribed) {
            // Send the email to the user.
        }
    }

    return 0;
}

int main() {
    init_mailing_list();

    // Add some users.
    add_user("John Doe", "john.doe@example.com");
    add_user("Jane Doe", "jane.doe@example.com");

    // Add some emails.
    add_email("Welcome to the mailing list", "This is a welcome message to the mailing list.");
    add_email("Important announcement", "This is an important announcement.");

    // Send an email.
    send_email("Important announcement", "This is an important announcement.");

    return 0;
}