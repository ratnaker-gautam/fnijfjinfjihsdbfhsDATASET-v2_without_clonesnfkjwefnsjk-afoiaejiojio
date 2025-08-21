//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_EMAIL_LENGTH 500
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char *email;
    char *password;
} user_t;

void login(user_t *user) {
    if (strcmp(user->email, "puzzling@example.com") == 0 &&
            strcmp(user->password, "puzzling123") == 0) {
        printf("Welcome, %s!\n", user->email);
    } else {
        printf("Invalid email or password. Try again? (y/n) ");
        char choice;
        scanf("%c", &choice);
        if (choice == 'y') {
            login(user);
        } else {
            printf("Goodbye! \n");
            exit(1);
        }
    }
}

void send_email(user_t *user, char *subject, char *message) {
    if (strcmp(user->email, "puzzling@example.com") == 0 &&
            strcmp(user->password, "puzzling123") == 0) {
        printf("Sending email...\n");
        // Simulate sending email by printing a success message
        printf("Email sent successfully! \n");
    } else {
        printf("Invalid email or password. Try again? (y/n) ");
        char choice;
        scanf("%c", &choice);
        if (choice == 'y') {
            send_email(user, subject, message);
        } else {
            printf("Goodbye! \n");
            exit(1);
        }
    }
}

int main() {
    user_t user = {
        .email = "puzzling@example.com",
        .password = "puzzling123"
    };

    char subject[] = "Puzzling email subject";
    char message[] = "This is a puzzling email message";

    login(&user);
    send_email(&user, subject, message);

    return 0;
}