//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAILS_PER_USER 10
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 100

// User data structure
typedef struct {
    char name[MAX_NAME_LEN];
    char emails[MAX_EMAILS_PER_USER][MAX_EMAIL_LEN];
    int num_emails;
} User;

// Mailing list data structure
typedef struct {
    User users[100];
    int num_users;
} MailingList;

// Function to add a new user to the mailing list
void add_user(MailingList* list) {
    printf("Enter the user's name: ");
    scanf("%s", list->users[list->num_users].name);

    int i = 0;
    while (i < MAX_EMAILS_PER_USER && list->users[list->num_users].num_emails < MAX_EMAILS_PER_USER) {
        printf("Enter the user's email #%d: ", i+1);
        scanf("%s", list->users[list->num_users].emails[i]);
        i++;
        list->users[list->num_users].num_emails++;
    }

    list->num_users++;
}

// Function to display all users in the mailing list
void display_users(MailingList* list) {
    printf("User List:\n");
    for (int i = 0; i < list->num_users; i++) {
        printf("Name: %s\n", list->users[i].name);
        printf("Email(s):\n");
        for (int j = 0; j < list->users[i].num_emails; j++) {
            printf("\t%s\n", list->users[i].emails[j]);
        }
        printf("\n");
    }
}

// Function to send an email to all users in the mailing list
void send_email(MailingList* list, char* subject, char* message) {
    printf("Sending email with subject: %s\n", subject);
    for (int i = 0; i < list->num_users; i++) {
        for (int j = 0; j < list->users[i].num_emails; j++) {
            printf("Sending email to %s...\n", list->users[i].emails[j]);
        }
    }
}

// Main function
int main() {
    MailingList list;
    list.num_users = 0;

    int choice;
    do {
        printf("Mailing List Manager\n");
        printf("1. Add User\n");
        printf("2. Display Users\n");
        printf("3. Send Email\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_user(&list);
                break;
            case 2:
                display_users(&list);
                break;
            case 3:
                char subject[MAX_SUBJECT_LEN];
                printf("Enter the email subject: ");
                scanf("%s", subject);
                char message[1000];
                printf("Enter the email message: ");
                scanf("%s", message);
                send_email(&list, subject, message);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}