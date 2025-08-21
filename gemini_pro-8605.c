//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[32];
    char email[32];
} subscriber;

subscriber subscribers[100];
int num_subscribers = 0;

void add_subscriber(char *name, char *email) {
    if (num_subscribers >= 100) {
        printf("Our mailing list is full! Sorry, %s, you'll have to wait for someone to unsubscribe.\n", name);
        return;
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;

    printf("Welcome aboard, %s! We're glad to have you on the list.\n", name);
}

void remove_subscriber(char *name) {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].name, name) == 0) {
            strcpy(subscribers[i].name, subscribers[num_subscribers - 1].name);
            strcpy(subscribers[i].email, subscribers[num_subscribers - 1].email);
            num_subscribers--;
            printf("So long, farewell, auf Wiedersehen, goodbye, %s! We'll miss you.\n", name);
            return;
        }
    }

    printf("Sorry, %s, but you're not on our list. Maybe you should try subscribing first?\n", name);
}

void send_email(char *subject, char *body) {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        printf("To: %s <%s>\n", subscribers[i].name, subscribers[i].email);
        printf("Subject: %s\n", subject);
        printf("%s\n\n", body);
    }
}

int main() {
    char input[100];
    char name[32];
    char email[32];
    char subject[100];
    char body[1000];

    while (1) {
        printf("> ");
        fgets(input, 100, stdin);

        if (strcmp(input, "add\n") == 0) {
            printf("Enter your name: ");
            fgets(name, 32, stdin);
            name[strlen(name) - 1] = '\0'; // remove newline

            printf("Enter your email address: ");
            fgets(email, 32, stdin);
            email[strlen(email) - 1] = '\0'; // remove newline

            add_subscriber(name, email);
        } else if (strcmp(input, "remove\n") == 0) {
            printf("Enter your name: ");
            fgets(name, 32, stdin);
            name[strlen(name) - 1] = '\0'; // remove newline

            remove_subscriber(name);
        } else if (strcmp(input, "send\n") == 0) {
            printf("Enter the subject of the email: ");
            fgets(subject, 100, stdin);
            subject[strlen(subject) - 1] = '\0'; // remove newline

            printf("Enter the body of the email: ");
            fgets(body, 1000, stdin);
            body[strlen(body) - 1] = '\0'; // remove newline

            send_email(subject, body);
        } else if (strcmp(input, "quit\n") == 0) {
            printf("Thanks for using our mailing list manager! Goodbye!\n");
            return 0;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    return 0;
}