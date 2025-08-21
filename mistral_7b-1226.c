//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SUBSCRIBERS 1000
#define LINE_LENGTH 256

typedef struct subscriber {
    char name[50];
    char email[100];
    bool active;
} subscriber;

subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char *name, char *email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Mailing list is full.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].active = true;
    num_subscribers++;
}

void remove_subscriber(char *email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            for (int j = i; j < num_subscribers - 1; j++) {
                subscribers[j] = subscribers[j + 1];
            }
            num_subscribers--;
            return;
        }
    }

    printf("Subscriber not found.\n");
}

void send_email(char *subject, char *message, bool to_all) {
    for (int i = 0; i < num_subscribers; i++) {
        if (to_all || subscribers[i].active) {
            printf("To: %s\n", subscribers[i].email);
            printf("Subject: %s\n", subject);
            printf("Message:\n%s\n", message);
            puts("");
        }
    }
}

void import_subscribers(char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char line[LINE_LENGTH];
    char *token = NULL;
    int count = 0;

    while (fgets(line, LINE_LENGTH, file) != NULL) {
        token = strtok(line, "\t ");
        if (token != NULL) {
            add_subscriber(token, strtok(NULL, "\n"));
            count++;
        }
    }

    fclose(file);
    printf("%d subscribers imported.\n", count);
}

int main() {
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");

    send_email("Welcome to our mailing list!", "Dear subscribers,\n\nWelcome to our new mailing list!\n\nBest regards,\nThe team.", true);

    import_subscribers("subscribers.txt");

    remove_subscriber("john.doe@example.com");

    send_email("New product announcement!", "We are pleased to announce the release of our latest product.\nContact us for more information.\n\nBest regards,\nThe team.", false);

    return 0;
}