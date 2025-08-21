//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_EMAILS 1000
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} user_t;

user_t users[MAX_USERS];
int num_users = 0;

void add_user() {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];

    printf("Enter your name: ");
    scanf("%s", name);

    printf("Enter your email: ");
    scanf("%s", email);

    strcpy(users[num_users].name, name);
    strcpy(users[num_users].email, email);

    num_users++;
}

void list_users() {
    printf("\nUser list:\n");
    for (int i = 0; i < num_users; i++) {
        printf("%d. %s - %s\n", i+1, users[i].name, users[i].email);
    }
}

void send_email(int user_index, char* subject, char* message) {
    printf("\nSending email to %s (%s)...", users[user_index].name, users[user_index].email);
}

int main() {
    int choice;

    do {
        printf("\nMailing list manager\n");
        printf("1. Add user\n");
        printf("2. List users\n");
        printf("3. Send email\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_user();
                break;
            case 2:
                list_users();
                break;
            case 3:
                int user_index;
                printf("Enter user index: ");
                scanf("%d", &user_index);
                char subject[MAX_EMAIL_LENGTH];
                char message[MAX_EMAIL_LENGTH];

                printf("Enter email subject: ");
                scanf("%s", subject);
                printf("Enter email message: ");
                scanf("%s", message);

                send_email(user_index, subject, message);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice!= 4);

    return 0;
}