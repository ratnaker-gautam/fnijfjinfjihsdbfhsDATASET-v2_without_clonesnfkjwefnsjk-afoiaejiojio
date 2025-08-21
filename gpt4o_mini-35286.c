//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_NAME_LENGTH 50
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
} Subscriber;

typedef struct {
    char listName[MAX_NAME_LENGTH];
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
} MailingList;

void initMailingList(MailingList *list, const char *name) {
    strncpy(list->listName, name, MAX_NAME_LENGTH);
    list->count = 0;
}

int addSubscriber(MailingList *list, const char *name, const char *email) {
    if (list->count >= MAX_SUBSCRIBERS) {
        printf("Subscriber limit reached! Cannot add more subscribers.\n");
        return -1;
    }
    strncpy(list->subscribers[list->count].name, name, MAX_NAME_LENGTH);
    strncpy(list->subscribers[list->count].email, email, MAX_NAME_LENGTH);
    list->count++;
    printf("Subscriber added: %s <%s>\n", name, email);
    return 0;
}

void displaySubscribers(const MailingList *list) {
    if (list->count == 0) {
        printf("No subscribers in the mailing list \"%s\" yet!\n", list->listName);
        return;
    }
    printf("Subscribers in \"%s\":\n", list->listName);
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s <%s>\n", i + 1, list->subscribers[i].name, list->subscribers[i].email);
    }
}

void sendMessage(const MailingList *list, const char *message) {
    if (list->count == 0) {
        printf("No subscribers to send message to!\n");
        return;
    }
    printf("Sending message to all subscribers of \"%s\":\n", list->listName);
    for (int i = 0; i < list->count; i++) {
        printf("To: %s <%s>\nMessage: %s\n", list->subscribers[i].name, list->subscribers[i].email, message);
    }
}

void displayMenu() {
    printf("\nMailing List Manager\n");
    printf("1. Add Subscriber\n");
    printf("2. Display Subscribers\n");
    printf("3. Send Message\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    MailingList myList;
    char name[MAX_NAME_LENGTH], email[MAX_NAME_LENGTH], message[MAX_MESSAGE_LENGTH];
    int choice;

    initMailingList(&myList, "Tech Enthusiasts");

    do {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // remove newline

                printf("Enter email: ");
                fgets(email, MAX_NAME_LENGTH, stdin);
                email[strcspn(email, "\n")] = 0; // remove newline

                addSubscriber(&myList, name, email);
                break;

            case 2:
                displaySubscribers(&myList);
                break;

            case 3:
                printf("Enter your message: ");
                fgets(message, MAX_MESSAGE_LENGTH, stdin);
                message[strcspn(message, "\n")] = 0; // remove newline
                
                sendMessage(&myList, message);
                break;

            case 4:
                printf("Exiting... Bye!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}