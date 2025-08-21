//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAILS_PER_USER 10

typedef struct user {
    char name[MAX_NAME_LEN];
    int num_emails;
    char *emails[MAX_EMAILS_PER_USER];
} User;

void add_email(User *user, char *email) {
    if (user->num_emails >= MAX_EMAILS_PER_USER) {
        printf("Sorry, %s has reached the maximum number of email addresses.\n", user->name);
        return;
    }
    user->emails[user->num_emails++] = strdup(email);
}

void send_email(User *user, char *subject, char *body) {
    int i;
    printf("Sending email to %s:\n", user->name);
    for (i = 0; i < user->num_emails; i++) {
        printf("  %s\n", user->emails[i]);
    }
}

int main() {
    User users[10];
    int num_users = 0;
    char input[1000];

    while (1) {
        printf("Enter a command (add/send/quit): ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "add") == 0) {
            printf("Enter name: ");
            fgets(input, sizeof(input), stdin);
            strtok(input, "\n");
            memset(users[num_users].name, 0, MAX_NAME_LEN);
            strcpy(users[num_users].name, input);
            num_users++;
        } else if (strcmp(input, "send") == 0) {
            printf("Enter email subject: ");
            fgets(input, sizeof(input), stdin);
            strtok(input, "\n");
            printf("Enter email body: ");
            fgets(input, sizeof(input), stdin);
            strtok(input, "\n");

            int user_index;
            printf("Enter user index: ");
            scanf("%d", &user_index);

            if (user_index >= num_users || user_index < 0) {
                printf("Invalid user index.\n");
            } else {
                send_email(&users[user_index], input, input + strlen(input) - 1);
            }
        } else if (strcmp(input, "quit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}