//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 64
#define MAX_EMAIL_LEN 256
#define MAX_SUBJECTS 100
#define MAX_MESSAGES 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char message[MAX_MESSAGES];
    time_t timestamp;
} Message;

FILE *contactsFile;
FILE *messagesFile;

void init() {
    contactsFile = fopen("contacts.txt", "r");
    if (contactsFile == NULL) {
        fprintf(stderr, "Error: Unable to open contacts file.\n");
        exit(1);
    }

    messagesFile = fopen("messages.txt", "r");
    if (messagesFile == NULL) {
        fprintf(stderr, "Error: Unable to open messages file.\n");
        exit(1);
    }
}

void cleanup() {
    fclose(contactsFile);
    fclose(messagesFile);
}

int loadContacts() {
    int count = 0;
    Contact contact;

    while (fscanf(contactsFile, "%s %s\n", contact.name, contact.email)!= EOF) {
        count++;
    }

    rewind(contactsFile);
    return count;
}

int loadMessages() {
    int count = 0;
    Message message;

    while (fscanf(messagesFile, "%s %s %ld\n", message.subject, message.message, &message.timestamp)!= EOF) {
        count++;
    }

    rewind(messagesFile);
    return count;
}

void saveContact(Contact contact) {
    fprintf(contactsFile, "%s %s\n", contact.name, contact.email);
}

void saveMessage(Message message) {
    fprintf(messagesFile, "%s %s %ld\n", message.subject, message.message, message.timestamp);
}

int main() {
    init();

    int numContacts = loadContacts();
    printf("Number of contacts: %d\n", numContacts);

    char name[MAX_NAME_LEN];
    printf("Enter name to search for: ");
    scanf("%s", name);

    Contact contact;
    int found = 0;

    while (fscanf(contactsFile, "%s %s\n", contact.name, contact.email)!= EOF) {
        if (strcmp(contact.name, name) == 0) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Contact not found.\n");
        cleanup();
        return 1;
    }

    int numMessages = loadMessages();
    printf("Number of messages: %d\n", numMessages);

    char subject[MAX_SUBJECTS];
    printf("Enter subject to search for: ");
    scanf("%s", subject);

    Message message;
    int messageFound = 0;

    while (fscanf(messagesFile, "%s %s %ld\n", message.subject, message.message, &message.timestamp)!= EOF) {
        if (strcmp(message.subject, subject) == 0) {
            messageFound = 1;
            break;
        }
    }

    if (!messageFound) {
        printf("Message not found.\n");
        cleanup();
        return 1;
    }

    printf("Message:\n%s\n", message.message);

    cleanup();
    return 0;
}