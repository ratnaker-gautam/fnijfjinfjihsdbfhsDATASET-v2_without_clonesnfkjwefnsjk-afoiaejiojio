//Code Llama-13B DATASET v1.0 Category: Email Client ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Email {
    char from[50];
    char to[50];
    char subject[100];
    char body[500];
};

int main() {
    struct Email email;
    int choice;

    while (1) {
        printf("Enter the email address of the sender: ");
        scanf("%s", email.from);

        printf("Enter the email address of the recipient: ");
        scanf("%s", email.to);

        printf("Enter the subject of the email: ");
        scanf("%s", email.subject);

        printf("Enter the body of the email: ");
        scanf("%s", email.body);

        printf("Enter the choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                send_email(&email);
                break;
            case 2:
                receive_email(&email);
                break;
            default:
                printf("Invalid choice\n");
                break;
        }
    }

    return 0;
}

void send_email(struct Email *email) {
    // Send the email
}

void receive_email(struct Email *email) {
    // Receive the email
}