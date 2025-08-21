//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 200
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Message;

typedef struct Node {
    Contact *contact;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

LinkedList *createLinkedList() {
    LinkedList *list = (LinkedList *)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void addContact(LinkedList *list, char *name, char *email) {
    Contact *contact = (Contact *)malloc(sizeof(Contact));
    strcpy(contact->name, name);
    strcpy(contact->email, email);
    Node *node = (Node *)malloc(sizeof(Node));
    node->contact = contact;
    node->next = NULL;
    if (list->head == NULL) {
        list->head = node;
    } else {
        Node *temp = list->head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = node;
    }
}

void sendMessage(LinkedList *list, char *subject, char *message) {
    Node *node = list->head;
    while (node!= NULL) {
        Message msg;
        strcpy(msg.subject, subject);
        strcpy(msg.message, message);
        sendEmail(node->contact->name, node->contact->email, msg);
        node = node->next;
    }
}

void sendEmail(char *name, char *email, Message msg) {
    printf("Sending email to %s (%s)\nSubject: %s\nMessage:\n%s\n", name, email, msg.subject, msg.message);
}

int main() {
    LinkedList *list = createLinkedList();
    addContact(list, "John Doe", "john.doe@example.com");
    addContact(list, "Jane Smith", "jane.smith@example.com");
    sendMessage(list, "Hello World!", "This is a test message.");
    return 0;
}