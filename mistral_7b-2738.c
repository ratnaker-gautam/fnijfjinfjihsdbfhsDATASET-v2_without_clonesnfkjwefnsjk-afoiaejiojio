//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Subscriber {
    char name[50];
    char email[100];
    struct Subscriber *next;
} Subscriber;

typedef struct List {
    Subscriber *head;
    Subscriber *tail;
    int count;
} List;

List list = {NULL, NULL, 0};

void addSubscriber(Subscriber *newSubscriber) {
    if (list.head == NULL) {
        list.head = newSubscriber;
        list.tail = newSubscriber;
    } else {
        list.tail->next = newSubscriber;
        list.tail = newSubscriber;
    }
    list.count++;
}

bool removeSubscriber(char *email) {
    Subscriber *current = list.head;
    Subscriber *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            if (previous == NULL) {
                list.head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            list.count--;
            return true;
        }
        previous = current;
        current = current->next;
    }

    return false;
}

void sendEmail(char *subject, char *message, char *to) {
    Subscriber *current = list.head;

    while (current != NULL) {
        if (strcmp(current->email, to) == 0) {
            printf("%s %s: %s\n", current->name, "Email Received", message);
            break;
        }
        current = current->next;
    }

    if (current == NULL) {
        printf("%s %s: Unknown recipient.\n", "Error", "Email Not Sent");
    }
}

int main() {
    Subscriber newSubscriber;

    strcpy(newSubscriber.name, "John Doe");
    strcpy(newSubscriber.email, "john.doe@futuremail.com");

    addSubscriber(&newSubscriber);

    strcpy(newSubscriber.name, "Jane Doe");
    strcpy(newSubscriber.email, "jane.doe@futuremail.com");

    addSubscriber(&newSubscriber);

    sendEmail("Welcome to FutureMail!", "Dear User,\nWelcome to FutureMail, your new email service.\nBest regards,\nThe FutureMail Team.", "john.doe@futuremail.com");

    bool success = removeSubscriber("john.doe@futuremail.com");

    if (success) {
        printf("%s %s: Subscriber removed successfully.\n", "Info", "Subscriber Removed");
    } else {
        printf("%s %s: Subscriber not found.\n", "Error", "Subscriber Not Found");
    }

    sendEmail("Important Update", "We have updated our privacy policy.\nFor more information, please visit our website.\nBest regards,\nThe FutureMail Team.", "jane.doe@futuremail.com");

    return 0;
}