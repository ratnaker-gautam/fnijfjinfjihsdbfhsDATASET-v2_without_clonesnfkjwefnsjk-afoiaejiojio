//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100

typedef struct {
    char name[50];
    char email[50];
} subscriber;

void add_subscriber(subscriber *list, char *name, char *email) {
    int i;
    for (i = 0; i < MAX_LIST_SIZE; i++) {
        if (strcmp(list[i].name, "") == 0) {
            strcpy(list[i].name, name);
            strcpy(list[i].email, email);
            break;
        }
    }
}

void remove_subscriber(subscriber *list, char *name) {
    int i, j;
    for (i = 0; i < MAX_LIST_SIZE; i++) {
        if (strcmp(list[i].name, name) == 0) {
            for (j = i; j < MAX_LIST_SIZE - 1; j++) {
                strcpy(list[j].name, list[j + 1].name);
                strcpy(list[j].email, list[j + 1].email);
            }
            strcpy(list[MAX_LIST_SIZE - 1].name, "");
            strcpy(list[MAX_LIST_SIZE - 1].email, "");
            break;
        }
    }
}

void send_email(subscriber *list, char *subject, char *message) {
    int i;
    for (i = 0; i < MAX_LIST_SIZE; i++) {
        if (strcmp(list[i].name, "") != 0) {
            printf("Sending email to %s at %s\n", list[i].name, list[i].email);
        }
    }
}

int main() {
    subscriber list[MAX_LIST_SIZE];
    char name[50];
    char email[50];
    char subject[50];
    char message[50];

    int i;
    for (i = 0; i < MAX_LIST_SIZE; i++) {
        strcpy(list[i].name, "");
        strcpy(list[i].email, "");
    }

    printf("Enter the name of the subscriber: ");
    scanf("%s", name);
    printf("Enter the email of the subscriber: ");
    scanf("%s", email);
    add_subscriber(list, name, email);

    printf("Enter the subject of the email: ");
    scanf("%s", subject);
    printf("Enter the message of the email: ");
    scanf("%s", message);
    send_email(list, subject, message);

    printf("Enter the name of the subscriber to be removed: ");
    scanf("%s", name);
    remove_subscriber(list, name);

    return 0;
}