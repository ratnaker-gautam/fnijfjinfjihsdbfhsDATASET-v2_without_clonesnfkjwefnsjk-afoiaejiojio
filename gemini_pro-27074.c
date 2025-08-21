//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_EMAIL_LENGTH 100

struct email {
    char sender[MAX_EMAIL_LENGTH];
    char recipient[MAX_EMAIL_LENGTH];
    char subject[MAX_EMAIL_LENGTH];
    char body[MAX_EMAIL_LENGTH];
};

struct user {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    struct email emails[MAX_EMAIL_LENGTH];
    int num_emails;
};

struct mailing_list {
    char name[MAX_EMAIL_LENGTH];
    struct user users[MAX_USERS];
    int num_users;
};

void add_user(struct mailing_list *list, char *name, char *email);
void remove_user(struct mailing_list *list, char *name);
void send_email(struct mailing_list *list, char *sender, char *recipient, char *subject, char *body);
void print_emails(struct mailing_list *list, char *user);

int main() {
    struct mailing_list list;
    strcpy(list.name, "My Mailing List");
    list.num_users = 0;

    // Add some users to the mailing list.
    add_user(&list, "John Doe", "john.doe@example.com");
    add_user(&list, "Jane Doe", "jane.doe@example.com");
    add_user(&list, "Bob Smith", "bob.smith@example.com");

    // Send an email to all users on the mailing list.
    send_email(&list, "John Doe", "All Users", "Test Email", "This is a test email.");

    // Print the emails for a specific user.
    print_emails(&list, "John Doe");

    return 0;
}

void add_user(struct mailing_list *list, char *name, char *email) {
    // Check if the user already exists.
    for (int i = 0; i < list->num_users; i++) {
        if (strcmp(list->users[i].name, name) == 0) {
            printf("Error: User %s already exists.\n", name);
            return;
        }
    }

    // Add the new user to the mailing list.
    strcpy(list->users[list->num_users].name, name);
    strcpy(list->users[list->num_users].email, email);
    list->users[list->num_users].num_emails = 0;
    list->num_users++;
}

void remove_user(struct mailing_list *list, char *name) {
    // Find the index of the user to be removed.
    int index = -1;
    for (int i = 0; i < list->num_users; i++) {
        if (strcmp(list->users[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the user was not found, print an error message.
    if (index == -1) {
        printf("Error: User %s not found.\n", name);
        return;
    }

    // Remove the user from the mailing list.
    for (int i = index; i < list->num_users - 1; i++) {
        list->users[i] = list->users[i + 1];
    }
    list->num_users--;
}

void send_email(struct mailing_list *list, char *sender, char *recipient, char *subject, char *body) {
    // Find the sender and recipient users.
    struct user *sender_user = NULL;
    struct user *recipient_user = NULL;
    for (int i = 0; i < list->num_users; i++) {
        if (strcmp(list->users[i].name, sender) == 0) {
            sender_user = &list->users[i];
        }
        if (strcmp(list->users[i].name, recipient) == 0) {
            recipient_user = &list->users[i];
        }
    }

    // If the sender or recipient user was not found, print an error message.
    if (sender_user == NULL) {
        printf("Error: Sender %s not found.\n", sender);
        return;
    }
    if (recipient_user == NULL) {
        printf("Error: Recipient %s not found.\n", recipient);
        return;
    }

    // Add the email to the sender's emails.
    strcpy(sender_user->emails[sender_user->num_emails].sender, sender);
    strcpy(sender_user->emails[sender_user->num_emails].recipient, recipient);
    strcpy(sender_user->emails[sender_user->num_emails].subject, subject);
    strcpy(sender_user->emails[sender_user->num_emails].body, body);
    sender_user->num_emails++;

    // Add the email to the recipient's emails.
    strcpy(recipient_user->emails[recipient_user->num_emails].sender, sender);
    strcpy(recipient_user->emails[recipient_user->num_emails].recipient, recipient);
    strcpy(recipient_user->emails[recipient_user->num_emails].subject, subject);
    strcpy(recipient_user->emails[recipient_user->num_emails].body, body);
    recipient_user->num_emails++;
}

void print_emails(struct mailing_list *list, char *user) {
    // Find the user whose emails are to be printed.
    struct user *user_ptr = NULL;
    for (int i = 0; i < list->num_users; i++) {
        if (strcmp(list->users[i].name, user) == 0) {
            user_ptr = &list->users[i];
            break;
        }
    }

    // If the user was not found, print an error message.
    if (user_ptr == NULL) {
        printf("Error: User %s not found.\n", user);
        return;
    }

    // Print the user's emails.
    for (int i = 0; i < user_ptr->num_emails; i++) {
        printf("From: %s\n", user_ptr->emails[i].sender);
        printf("To: %s\n", user_ptr->emails[i].recipient);
        printf("Subject: %s\n", user_ptr->emails[i].subject);
        printf("Body: %s\n", user_ptr->emails[i].body);
        printf("\n");
    }
}