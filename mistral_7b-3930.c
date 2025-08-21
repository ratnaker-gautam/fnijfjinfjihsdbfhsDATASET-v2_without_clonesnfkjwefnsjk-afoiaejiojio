//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LIST_SIZE 1000
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_LIST_SIZE];
    int count;
} MailingList;

void initMailingList(MailingList* list) {
    list->count = 0;
}

bool isEmailValid(const char* email) {
    int atPos = -1;
    int dotPos = -1;

    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') {
            atPos = i;
        } else if (email[i] == '.') {
            dotPos = i;
        }

        if (atPos != -1 && dotPos != -1 && i > atPos + 1) {
            break;
        }

        if (isalnum(email[i]) || email[i] == '.' || email[i] == '_') {
            continue;
        }

        return false;
    }

    if (atPos == -1 || dotPos == -1) {
        return false;
    }

    return true;
}

void addSubscriber(MailingList* list, const char* name, const char* email) {
    if (list->count >= MAX_LIST_SIZE) {
        printf("Mailing list is full.\n");
        return;
    }

    strcpy(list->subscribers[list->count].name, name);

    if (isEmailValid(email)) {
        strcpy(list->subscribers[list->count].email, email);
        list->count++;
    } else {
        printf("Invalid email address: %s\n", email);
    }
}

void printSubscribers(const MailingList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s (%s)\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

int main() {
    MailingList list;
    initMailingList(&list);

    addSubscriber(&list, "John Doe", "john.doe@example.com");
    addSubscriber(&list, "Jane Doe", "jane.doe@example.com");
    addSubscriber(&list, "Bob Smith", "bob.smith@example.com");

    printSubscribers(&list);

    return 0;
}